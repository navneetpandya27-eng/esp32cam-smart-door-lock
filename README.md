# ESP32-CAM Smart Door Lock
Watch a live camera stream in a browser and unlock the door over WiFi.

## Demo
![Project demo](IMG_20261230_174531.jpg)

## Parts
AI Thinker ESP32-CAM, FTDI programmer, relay module, 12V solenoid lock, 12V supply, 5V supply

## Wiring
- Relay IN: GPIO13
- Lock on 12V through relay COM/NO, with a diode across the lock

## Setup
1. Copy `secrets.example.h` to `secrets.h` in the `cam_lock` folder and fill in your details.
2. Select board "AI Thinker ESP32-CAM".
3. Connect GPIO0 to GND and upload, then remove the wire and reset.
4. Open Serial Monitor at 115200 and visit the printed IP.

## Note
For use on a trusted local network only.
