/*
  Rui Santos & Sara Santos - Random Nerd Tutorials
  Complete project details at https://RandomNerdTutorials.com/get-change-esp32-esp8266-mac-address-arduino/
  Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files.  
  The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.
*/

#include <esp_now.h>
#include <WiFi.h>

// Pines 
#define BTN_X_AXIS    34
#define BTN_Y_AXIS    35
#define BTN_SWITCH2   14

uint8_t MACreceiver[] = {0xF4, 0x65, 0x0B, 0x44, 0xE9, 0x74}; // MAC master
// f4:65:0b:44:e9:74

String success;

typedef struct struct_message {
  char z[2];
} struct_message;
// Create a struct_message called sendingReadings to hold readings
struct_message sendingReadings;

esp_now_peer_info_t peerInfo;

// Antirebote - Estados anteriores de los botones
bool prevSwitchButton = true;
String lastJoyD = "";

//************************************************************
// Función Callback cuando se envía un dato
//************************************************************
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("\r\nLast Packet Send Status:\t");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
}

//************************************************************
//************************************************************
void setup() {
  // Init Serial Monitor
  Serial.begin(115200);
  initESPNOW();
    pinMode(BTN_SWITCH2, INPUT_PULLUP);  // switch1 del joystick

}

//************************************************************
// Loop Principal
//************************************************************

void loop() {
  
  checkingB(BTN_SWITCH2, prevSwitchButton, "R");

  checkingJoy();

  delay(100);
}


void initESPNOW(void) {
  // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);
  
  // Init ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  esp_now_register_send_cb(OnDataSent);

  // Register peer
  memcpy(peerInfo.peer_addr, MACreceiver, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  // Add peer
  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
    return;
  }

}

void checkingB(uint8_t pin, bool &last, const char *label) {
  bool nowS = digitalRead(pin);

  if (last == HIGH && nowS == LOW) {
    Serial.print("Botón presionado: ");
    Serial.println(label); 
    strcpy(sendingReadings.z, label);

   // Send message via ESP-NOW
  esp_err_t result = esp_now_send(MACreceiver, (uint8_t *) &sendingReadings, sizeof(sendingReadings));

  if (result == ESP_OK) {
    Serial.println("Sent with success");
  }
  else {
    Serial.println("Error sending the data");
  }
  }
  last = nowS;
}

void checkingJoy() {
  int X = analogRead(BTN_X_AXIS);
  int Y = analogRead(BTN_Y_AXIS);
  const int min = 1300;
  const int max = 2900;
  String dir = "";

  if (X < min) {
    dir = "K";
  }
  else if (X > max) {
    dir = "I"; 
  }
  else if (Y < min) {
    dir = "J";
  }
  else if (Y > max) {
    dir = "L";
  }
  else dir = "M";

  if (dir != lastJoyD) {
    Serial.println("Joystick:");
    Serial.println(dir);

    strcpy(sendingReadings.z, dir.c_str());

  // Send message via ESP-NOW
  esp_err_t result = esp_now_send(MACreceiver, (uint8_t *) &sendingReadings, sizeof(sendingReadings));

  if (result == ESP_OK) {
    Serial.println("Sent with success");
  }
  else {
    Serial.println("Error sending the data");
  }

    lastJoyD = dir;
  }
}
