const int PWM_PIN = 10;  // Arduino 헤더 D10 (PWM 수업 때 쓴 핀이면 그 핀으로)
const int DUTY    = 64;  // 64 ≈ 25%, 128 ≈ 50%, 191 ≈ 75% (0~255)
 
void setup() {
  analogWriteFrequency(1000);  // PWM 주파수 1 kHz
  analogWrite(PWM_PIN, DUTY);  // 출력 시작
}
 
void loop() { }