#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "esp_camera.h"
#include "img_converters.h"
#include "camera_config.h"

WebServer server(80);

struct JpgOut { uint8_t* buf; size_t cap; size_t len; bool overflow; };

size_t storeJpg(void* arg, size_t index, const void* data, size_t len) {
  JpgOut* out = (JpgOut*)arg;
  if (index + len > out->cap) { out->overflow = true; return 0; }
  if (len) memcpy(out->buf + index, data, len);
  out->len = index + len;
  return len;
}

void handleCapture() {
  camera_fb_t* fb = esp_camera_fb_get();
  if (!fb) {
    server.send(500, "text/plain", "Camera capture failed");
    return;
  }

  size_t pixels = fb->width * fb->height;

  // Grayscale from the green channel, written to the first half of the buffer
  for (size_t i = 0; i < pixels; i++) {
    uint8_t hi = fb->buf[2 * i];
    uint8_t lo = fb->buf[2 * i + 1];
    fb->buf[i] = (((hi & 0x07) << 3) | (lo >> 5)) << 2;
  }

  // The JPEG is built in the second half
  JpgOut out = { fb->buf + pixels, fb->len - pixels, 0, false };
  bool ok = fmt2jpg_cb(fb->buf, pixels, fb->width, fb->height,
                       PIXFORMAT_GRAYSCALE, 95, storeJpg, &out);

  if (ok && !out.overflow) {
    server.send_P(200, "image/jpeg", (const char*)out.buf, out.len);
  } else {
    server.send(500, "text/plain", "JPEG conversion failed");
  }
  esp_camera_fb_return(fb);
}

void handleRoot() {
  server.send(200, "text/html",
    "<!doctype html><link rel='icon' href='data:,'>"
    "<img src='/capture' style='width:100%'>");
}

void setFlash(bool on) {
  digitalWrite(FLASH_LED_PIN, on ? HIGH : LOW);
  server.send(200, "text/plain", on ? "Flash on" : "Flash off");
}

void setup() {
  Serial.begin(115200);
  pinMode(FLASH_LED_PIN, OUTPUT);
  digitalWrite(FLASH_LED_PIN, LOW);
  delay(300);

  camera_config_t config = makeCameraConfig();
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed: 0x%x\n", err);
    return;
  }

  sensor_t* s = esp_camera_sensor_get();
  s->set_vflip(s, 1);

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  WiFi.setSleep(false);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  server.on("/", handleRoot);
  server.on("/capture", handleCapture);
  server.on("/flash_on",  []() { setFlash(true); });
  server.on("/flash_off", []() { setFlash(false); });
  server.begin();

  Serial.printf("\nConnected! Open http://%s/\n", WiFi.localIP().toString().c_str());
}

void loop() {
  server.handleClient();
}
