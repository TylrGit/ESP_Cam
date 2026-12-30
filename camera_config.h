#pragma once
#include "esp_camera.h"

#define FLASH_LED_PIN 4

// AI-Thinker ESP32-CAM
inline camera_config_t makeCameraConfig() {
  camera_config_t c = {};

  // pins
  c.pin_pwdn     = 32;
  c.pin_reset    = -1;
  c.pin_xclk     = 0;
  c.pin_sccb_sda = 26;
  c.pin_sccb_scl = 27;
  c.pin_d7       = 35;
  c.pin_d6       = 34;
  c.pin_d5       = 39;
  c.pin_d4       = 36;
  c.pin_d3       = 21;
  c.pin_d2       = 19;
  c.pin_d1       = 18;
  c.pin_d0       = 5;
  c.pin_vsync    = 25;
  c.pin_href     = 23;
  c.pin_pclk     = 22;

  // capture settings
  c.ledc_channel = LEDC_CHANNEL_0;
  c.ledc_timer   = LEDC_TIMER_0;
  c.xclk_freq_hz = 8000000;
  c.pixel_format = PIXFORMAT_RGB565;
  c.frame_size   = FRAMESIZE_UXGA;
  c.fb_location  = CAMERA_FB_IN_PSRAM;
  c.jpeg_quality = 12;
  c.fb_count     = 1;
  c.grab_mode    = CAMERA_GRAB_WHEN_EMPTY;
  return c;
}

const char* WIFI_SSID = "r0b_guest";
const char* WIFI_PASS = "blackcat";
