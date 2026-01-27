#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>

// Super Mini 內建 LED 通常在 GPIO 8
#define LED_PIN 8 
#define M1_IN1 4  // 接 DRV8833 的 IN1
#define M1_IN2 5  // 接 DRV8833 的 IN2

// 資料結構：必須與發送端完全一致
typedef struct struct_message {
  bool led;
  int motor; 
} struct_message;

struct_message recvData;

// ESP-NOW 接收回調函數
void OnDataRecv(const esp_now_recv_info *info, const uint8_t *incomingData, int len) {
  memcpy(&recvData, incomingData, sizeof(recvData));

  // 控制內建 LED (Super Mini 通常是低電位亮)
  digitalWrite(LED_PIN, recvData.led ? LOW : HIGH); 

  // 將 0-4095 轉換為 0-255 (PWM)
  int speed = map(recvData.motor, 0, 4095, 0, 255);

  // 馬達控制邏輯
  analogWrite(M1_IN1, speed);
  digitalWrite(M1_IN2, LOW);

  // 序列埠監控
  Serial.print("收到數據 - 燈號: ");
  Serial.print(recvData.led ? "開" : "關");
  Serial.print(" | 速度: ");
  Serial.println(speed);
}

void setup() {
  // --- 關鍵修復：確保序列埠初始化 ---
  Serial.begin(115200);
  
  // 等待序列埠準備好 (針對 C3 晶片優化)
  while (!Serial && millis() < 5000) {
    delay(10);
  }
  
  delay(1000);
  Serial.println("\n--- ESP32 Super Mini 接收端啟動 ---");

  pinMode(LED_PIN, OUTPUT);
  pinMode(M1_IN1, OUTPUT);
  pinMode(M1_IN2, OUTPUT);

  // 初始狀態
  digitalWrite(LED_PIN, HIGH); // 關燈
  digitalWrite(M1_IN1, LOW);
  digitalWrite(M1_IN2, LOW);

  WiFi.mode(WIFI_STA);
  esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW 初始化失敗");
    return;
  }
  
  esp_now_register_recv_cb(OnDataRecv);
  Serial.println("ESP-NOW 準備就緒，等待資料...");
}

// *** 絕對不能刪除下面這段，即便它是空的 ***
void loop() {
  // 保持空白即可
}
