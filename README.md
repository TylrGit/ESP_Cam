# 1. Build (test)
arduino-cli compile --libraries libraries --fqbn esp32:esp32:esp32cam --build-path build .

# 2. Build and flash (IO0 -> GND, power cycle 5V first)
arduino-cli compile --libraries libraries --fqbn esp32:esp32:esp32cam --build-path build -u -p COM7 .

# 3. Clean (hard reset)
arduino-cli cache clean && rmdir /s /q build

# 4. Serial monitor (remove IO0 jumper, power cycle 5V first)
arduino-cli monitor -p COM7 -c baudrate=115200

# Reconfigure compile_commands.json for clangd
arduino-cli compile --libraries ./libraries --fqbn esp32:esp32:esp32cam --only-compilation-database --build-path build .
