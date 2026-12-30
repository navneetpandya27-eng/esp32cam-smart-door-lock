# ESP32-CAM Smart Door Lock
See who is at the door from a phone browser and unlock it over WiFi.

## Parts
AI Thinker ESP32-CAM, FTDI programmer, relay module (active-high), 12V solenoid lock, 12V supply, 5V 2A supply, 1N4007 diode

## Wiring
- Relay IN: GPIO13
- Lock on 12V through relay COM/NO, diode across the lock

## Setup
1. Copy `secrets.example.h` to `secrets.h` and fill in your details.
2. Select board "AI Thinker ESP32-CAM" and upload (GPIO0 to GND while uploading).
3. Remove the GPIO0 jumper, reset, open Serial Monitor at 115200 and visit the printed IP.

## Note
For demo use on a trusted local network only. Do not expose it to the internet.
