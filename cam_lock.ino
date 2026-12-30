// AI Thinker ESP32-CAM: live stream + unlock
#include <WiFi.h>
#include <WebServer.h>
#include "esp_camera.h"
#include "secrets.h"

const int RELAY = 13;
const unsigned long OPEN_MS = 5000;
WebServer server(80);
WiFiServer streamServer(81);
WiFiClient viewer;
String key;
unsigned long openedAt = 0;
bool isOpen = false;

bool authed() {
  if (server.authenticate(WEB_USER, WEB_PASS)) return true;
  server.requestAuthentication();
  return false;
}

void handleRoot() {
  if (!authed()) return;
  String url = "http://" + WiFi.localIP().toString() + ":81/?key=" + key;
  server.send(200, "text/html",
    "<meta name=viewport content='width=device-width'><h2>Door</h2>"
    "<img src='" + url + "' style='width:100%'>"
    "<form method=post action=/unlock><button>Unlock</button></form>");
}

void handleUnlock() {
  if (!authed()) return;
  digitalWrite(RELAY, HIGH);
  isOpen = true;
  openedAt = millis();
  server.sendHeader("Location", "/");
  server.send(303);
}

void acceptViewer() {
  WiFiClient c = streamServer.available();
  if (!c) return;
  c.setTimeout(1000);
  String line = c.readStringUntil('\n');
  if (line.indexOf("key=" + key) < 0) { c.stop(); return; }
  viewer.stop();
  viewer = c;
  viewer.print("HTTP/1.1 200 OK\r\n"
               "Content-Type: multipart/x-mixed-replace; boundary=frame\r\n\r\n");
}

void sendFrame() {
  if (!viewer.connected()) return;
  camera_fb_t *fb = esp_camera_fb_get();
  if (!fb) return;
  viewer.printf("--frame\r\nContent-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n",
                (unsigned)fb->len);
  viewer.write(fb->buf, fb->len);
  viewer.print("\r\n");
  esp_camera_fb_return(fb);
}

void setup() {
  Serial.begin(115200);
  pinMode(RELAY, OUTPUT);
  digitalWrite(RELAY, LOW);

  camera_config_t c = {};
  c.pin_pwdn = 32; c.pin_reset = -1; c.pin_xclk = 0;
  c.pin_sccb_sda = 26; c.pin_sccb_scl = 27;
  c.pin_d7 = 35; c.pin_d6 = 34; c.pin_d5 = 39; c.pin_d4 = 36;
  c.pin_d3 = 21; c.pin_d2 = 19; c.pin_d1 = 18; c.pin_d0 = 5;
  c.pin_vsync = 25; c.pin_href = 23; c.pin_pclk = 22;
  c.ledc_channel = LEDC_CHANNEL_0; c.ledc_timer = LEDC_TIMER_0;
  c.xclk_freq_hz = 20000000;
  c.pixel_format = PIXFORMAT_JPEG;
  c.frame_size = FRAMESIZE_QVGA;
  c.jpeg_quality = 12;
  c.fb_count = 1;
  if (esp_camera_init(&c) != ESP_OK) Serial.println("Camera init failed");

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(500);
  Serial.println(WiFi.localIP());

  key = String(esp_random(), HEX);
  server.on("/", handleRoot);
  server.on("/unlock", HTTP_POST, handleUnlock);
  server.begin();
  streamServer.begin();
}

void loop() {
  server.handleClient();
  acceptViewer();
  sendFrame();
  if (isOpen && millis() - openedAt >= OPEN_MS) {
    digitalWrite(RELAY, LOW);
    isOpen = false;
  }
}
