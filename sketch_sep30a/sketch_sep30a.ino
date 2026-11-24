// 버튼으로 가르치는 자동 조명
const int SW_ON   = D2;   // 누르면 "지금은 켜야 해" (정답 1)
const int SW_OFF  = D3;   // 누르면 "지금은 꺼야 해" (정답 0)
const int LED_EXT = D7;   // 외부 LED = 보드의 판단
const int BUZ     = D6;   // 부저 = 보드의 대답
 
const int MAXN = 30;      // 최대 예시 수
float X[MAXN];            // 그때의 밝기 (0 ~ 1)
int   T[MAXN];            // 그때의 정답 (0 또는 1)
int   n = 0;              // 지금까지 모은 예시 수
 
float w = 0, b = 0;       // 0에서 시작
float lr = 0.25;          // 학습률
 
float readLight() {
  return analogRead(A0) / 4095.0;
}
 
int predict(float x) {
  return (w * x + b > 0) ? 1 : 0;
}
 
// 모은 예시 전체로 학습 (지난 시간 train과 같은 방법). 다 맞히면 true
bool train() {
  for (int epoch = 1; epoch <= 200; epoch++) {
    int errors = 0;
    for (int i = 0; i < n; i++) {
      int e = T[i] - predict(X[i]);
      if (e != 0) errors++;
      w += lr * e * X[i];
      b += lr * e;
    }
    if (errors == 0) return true;
  }
  return false;   // 200바퀴 안에 못 끝냄
}
 
void printStatus(bool ok) {
  Serial.print("n ");    Serial.print(n);
  Serial.print(" | x "); Serial.print(X[n-1]);
  Serial.print(" t ");   Serial.print(T[n-1]);
  Serial.print(" | w "); Serial.print(w);
  Serial.print(" b ");   Serial.print(b);
  if (w != 0) {
    Serial.print(" | th "); Serial.print(-b / w);   // 기준 밝기
  }
  Serial.println(ok ? " | OK" : " | FAIL");
}
 
// 버튼 하나 누름 = 예시 하나 추가 + 다시 학습
void teach(int pin, int label) {
  if (n >= MAXN) {                 // 공책이 가득 참 → 리셋 버튼
    tone(BUZ, 200, 500);
  } else {
    X[n] = readLight();            // 지금 밝기와
    T[n] = label;                  // 정답을 적어 두고
    n++;
    bool ok = train();             // 전체로 다시 학습
    if (ok) tone(BUZ, 1000, 80);   // 짧고 높은 '삑' = 배웠어요
    else    tone(BUZ, 200, 600);   // 길고 낮은 '뚜' = 헷갈려요
    printStatus(ok);
  }
  while (digitalRead(pin) == LOW) delay(10);   // 손 뗄 때까지
  delay(50);
}
 
void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  pinMode(SW_ON, INPUT_PULLUP);
  pinMode(SW_OFF, INPUT_PULLUP);
  pinMode(LED_EXT, OUTPUT);
  pinMode(BUZ, OUTPUT);
}
 
void loop() {
  if (digitalRead(SW_ON) == LOW)  teach(SW_ON, 1);
  if (digitalRead(SW_OFF) == LOW) teach(SW_OFF, 0);
  digitalWrite(LED_EXT, predict(readLight()));   // 추론
  delay(20);
}

