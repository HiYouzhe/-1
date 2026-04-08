// --- 接腳定義 ---
#define BTN_PIN     22    // 按鈕輸入 (按下為 HIGH)
#define COM1_PIN    30    // 第一位數控制腳 (接 PNP 電晶體)
#define SEG_A       38    // 七段顯示器 A 段
#define SEG_B       39    // 七段顯示器 B 段
#define SEG_C       40    // 七段顯示器 C 段
#define SEG_D       41    // 七段顯示器 D 段
#define SEG_E       42    // 七段顯示器 E 段
#define SEG_F       43    // 七段顯示器 F 段
#define SEG_G       44    // 七段顯示器 G 段
#define DOT_PIN     45    // 小數點 DP

// --- 共陽極 0-9 編碼 (0 為亮，1 為暗) ---
// 編碼順序對應 A, B, C, D, E, F, G
const byte numbers[10][7] = {
  {0,0,0,0,0,0,1}, // 0
  {1,0,0,1,1,1,1}, // 1
  {0,0,1,0,0,1,0}, // 2
  {0,0,0,0,1,1,0}, // 3
  {1,0,0,1,1,0,0}, // 4
  {0,1,0,0,1,0,0}, // 5
  {0,1,0,0,0,0,0}, // 6
  {0,0,0,1,1,1,1}, // 7
  {0,0,0,0,0,0,0}, // 8
  {0,0,0,0,1,0,0}  // 9
};

// --- 變數宣告 ---
int lastBtnState = LOW;   // 儲存上一次按鈕狀態
int count = 0;            // 目前計數值 (0-9)
bool isDisplaying = false; // 是否已按下第一次並開始顯示

const int segPins[] = {SEG_A, SEG_B, SEG_C, SEG_D, SEG_E, SEG_F, SEG_G};

void setup() {
  // 設定按鈕
  pinMode(BTN_PIN, INPUT);
  
  // 設定控制腳
  pinMode(COM1_PIN, OUTPUT);
  pinMode(DOT_PIN, OUTPUT);
  
  // 初始化：PNP 電晶體給 HIGH 為關閉
  digitalWrite(COM1_PIN, HIGH);
  digitalWrite(DOT_PIN, HIGH); // 小數點不亮

  // 初始化 A-G 接腳為輸出並預設不亮 (HIGH)
  for (int i = 0; i < 7; i++) {
    pinMode(segPins[i], OUTPUT);
    digitalWrite(segPins[i], HIGH);
  }
}

void loop() {
  // 1. 讀取按鈕並進行邊緣偵測 (Rising Edge)
  int currentBtnState = digitalRead(BTN_PIN);

  if (currentBtnState == HIGH && lastBtnState == LOW) {
    delay(30); // 簡易去彈跳 (Debounce)
    
    // 二次確認按鈕確實被按下
    if (digitalRead(BTN_PIN) == HIGH) {
      if (!isDisplaying) {
        // 第 1 次按下，開啟顯示並從 0 開始
        isDisplaying = true;
        count = 0;
      } else {
        // 之後每按一次數字 +1，超過 9 回到 0
        count = (count + 1) % 10;
      }
    }
  }
  
  // 更新舊狀態
  lastBtnState = currentBtnState;

  // 2. 顯示處理
  if (isDisplaying) {
    // 開啟 COM1 (根據電路圖 PNP 電晶體需給 LOW 導通)
    digitalWrite(COM1_PIN, LOW);
    
    // 輸出數字段位
    for (int i = 0; i < 7; i++) {
      digitalWrite(segPins[i], numbers[count][i]);
    }
  } else {
    // 尚未啟動前保持全暗
    digitalWrite(COM1_PIN, HIGH);
  }
}
