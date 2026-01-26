#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>

#define LED_PIN 2 // 大多數 ESP32 內建 LED 是 GPIO 2
#define MOTOR_VCC 3
#define MOTOR1_IN1 0
#define MOTOR1_IN2 1

typedef struct struct_message {
  bool led;
  int motorSpeed;
} struct_message;

struct_message recvData;

// 符合 ESP32 Core 3.0+ 版本的 Callback
void OnDataRecv(const esp_now_recv_info *info, const uint8_t *incomingData, int len) {
  memcpy(&recvData, incomingData, sizeof(recvData));

  // 根據收到的 true/false 控制燈號
  digitalWrite(LED_PIN, recvData.led ? HIGH : LOW);
  
  analogWrite(MOTOR_VCC, recvData.motorSpeed);

  Serial.print("收到本地端指令：");
  Serial.println(recvData.led ? "亮" : "暗");
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  
  WiFi.mode(WIFI_STA);
  esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE); // 必須與發送端一致

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW 初始化失敗");
    return;
  }

  esp_now_register_recv_cb(OnDataRecv);
  
  // 控制腳位暫定使馬達均前進（請將兩組控制腳位直接並聯到兩 pin）
  pinMode(MOTOR1_IN1, INPUT_PULLUP);
  pinMode(MOTOR1_IN2, INPUT);
}

void loop() {
  
}
