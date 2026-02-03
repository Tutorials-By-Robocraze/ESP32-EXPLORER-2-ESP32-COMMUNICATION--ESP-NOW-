
#include <esp_now.h>
#include <WiFi.h>

const int ledPin = 2; // GPIO pin where your LED is connected

struct_message data;

typedef struct struct_message {
char control;
} struct_message;

void onReceive(const uint8_t *macAddr, const uint8_t *incomingData, int len) {
memcpy(&data, incomingData, sizeof(data));
if (data.control == '1') {
digitalWrite(ledPin, HIGH); // Turn LED on

} else if (data.control == '0') {
digitalWrite(ledPin, LOW); // Turn LED off
}
}

void setup() {
Serial.begin(115200);

WiFi.mode(WIFI_STA);
pinMode(ledPin, OUTPUT);
digitalWrite(ledPin, LOW); // Initialize the LED to off

if (esp_now_init() != ESP_OK) {
Serial.println("Error initializing ESP-NOW");
return;
}

esp_now_register_recv_cb(onReceive);
}

void loop() {
// Keep checking for incoming messages
}