#include <esp_now.h>
#include <WiFi.h>

#define RX2 16 //RX2 
#define TX2 17 //TX2 / UART2

typedef struct struct_message {
  char z[2];
} struct_message;

// Variable global para guardar los datos recibidos
struct_message incomingReadings;

// Función callback
void OnDataRecv(const esp_now_recv_info_t *recv_info, const uint8_t *incomingData, int len) {
  memcpy(&incomingReadings, incomingData, sizeof(incomingReadings));
  Serial.print("Bytes received: ");
  Serial.println(incomingReadings.z);
  Serial2.print(incomingReadings.z);

/*
  // Mostrar dirección MAC del transmisor
  char macStr[18];
  snprintf(macStr, sizeof(macStr),
           "%02X:%02X:%02X:%02X:%02X:%02X",
           recv_info->src_addr[0], recv_info->src_addr[1], recv_info->src_addr[2],
           recv_info->src_addr[3], recv_info->src_addr[4], recv_info->src_addr[5]);
  Serial.print("MAC: ");
  Serial.println(macStr);
*/
}

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, RX2, TX2); // UART2
  WiFi.mode(WIFI_STA);


  if (esp_now_init() != ESP_OK) {
    Serial.println("Error inicializando ESP-NOW");
    return;
  }
  

  esp_now_register_recv_cb(OnDataRecv);
}

void loop() {
 
}









    