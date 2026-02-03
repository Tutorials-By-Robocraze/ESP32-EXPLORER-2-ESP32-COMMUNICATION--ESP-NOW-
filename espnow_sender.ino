
#include <esp_now.h>
#include <WiFi.h>

uint8_t broadcastAddress[] = {0x24, 0x6F, 0x28, 0xB8, 0xD4, 0xF1}; // Replace with your receiver's MAC
address
struct_message data;

typedef struct struct_message {
char control;
} struct_message;

void onSent(const uint8_t *macAddr, esp_now_send_status_t status) {
Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Message sent successfully" : "Message failed
to send");
}

void setup() {
Serial.begin(115200);

WiFi.mode(WIFI_STA);
if (esp_now_init() != ESP_OK) {
Serial.println("Error initializing ESP-NOW");
return;
}

esp_now_register_send_cb(onSent);

esp_now_peer_info_t peerInfo;
memcpy(peerInfo.peer_addr, broadcastAddress, 6);
peerInfo.channel = 0;
peerInfo.encrypt = false;

if (esp_now_add_peer(&peerInfo) != ESP_OK) {
Serial.println("Failed to add peer");
return;
}
}

void loop() {
char input = Serial.read();
if (input == '1') {
data.control = '1'; // Turn LED on
} else if (input == '0') {
data.control = '0'; // Turn LED off
}

esp_now_send(broadcastAddress, (uint8_t *) &data, sizeof(data));
delay(500);
}

