// 2026.01.20 ATtiny85 프로그램 준비 완료함.
//
#include "DigiMouse.h"

int buttonPin = 0;          // P0 핀
bool isClicking = false;    // 현재 클릭 중인지 상태 저장
bool lastButtonState = HIGH; // 이전 버튼 상태 저장

void setup() {
  // put your setup code here, to run once:
  // 보드를 꽂고 나서 5초 동안은 아무것도 안 함 (안전장치)
  // 이 시간 동안 문제가 생기면 코드를 다시 올리거나 뽑을 수 있습니다.
 // delay(5000);

  delay(5000);
  // 디지스파크의 내장 LED는 1번 핀에 연결되어 있습니다.
  pinMode(1, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);

  DigiMouse.begin(); // 마우스 기능 시작

  // [제안해주신 내용 적용]
  // 시작 직후 (0,0) 리포트를 보내 통신 상태의 기준점을 명확히 설정합니다.
  // 이는 초기 연결 안정성을 높이는 데 도움이 될 수 있습니다.
  DigiMouse.move(0, 0, 0);

  randomSeed(analogRead(3)); // P3의 노이즈로 랜덤 시드 생성

  // 준비 완료 표시: LED 3회 깜빡임
  for (int i = 0; i < 3; i++) {
    digitalWrite(1, HIGH);
    DigiMouse.delay(100);
    digitalWrite(1, LOW);
    DigiMouse.delay(100);
  }
  
}

void loop() {


  // 1. 버튼 상태 읽기 (디바운싱 고려)
  bool currentButtonState = digitalRead(buttonPin);

  // 2. 버튼이 눌러지는 순간 (High에서 Low로 변할 때) 감지
  if (lastButtonState == HIGH && currentButtonState == LOW) {
    isClicking = !isClicking; // 상태를 반전 (ON <-> OFF)
    digitalWrite(1, isClicking ? HIGH : LOW); // LED로 상태 표시
    DigiMouse.delay(200);     // 버튼 떨림 방지(디바운싱)를 위한 짧은 대기
  }
  lastButtonState = currentButtonState;

  // 3. 조이스틱 이동 (P2, P5)
  int valX = analogRead(1); // P2 (ADC1)
  int valY = analogRead(0); // P5 (ADC0), 저항 네트워크로 범위 ~512~1023

  // X축: 중앙 데드존 적용
  int moveX;
  if (valX >= 462 && valX <= 562) {
    moveX = 0;
  } else {
    moveX = map(valX, 0, 1023, -5, 5);
  }

  // Y축: 저항 네트워크로 비선형, 중앙 데드존 적용
  int moveY;
  if (valY >= 746 && valY <= 846) {
    moveY = 0;
  } else if (valY < 746) {
    moveY = map(valY, 512, 746, -5, -1);
  } else {
    moveY = map(valY, 846, 1023, 1, 5);
  }
  moveY = constrain(moveY, -5, 5);

  // 4. 연속 클릭 로직
  if (isClicking) {
  // 사람이 조이스틱을 잡고 있을 때 생기는 미세한 흔들림(Jitter) 추가
  // 조이스틱을 움직이지 않아도 0, -1, 1 중 하나가 랜덤하게 더해집니다.    
    moveX += random(-1, 2); 
    moveY += random(-1, 2);

    // 1. 클릭 시작 (누름)
    DigiMouse.setButtons(1 << 0);
    DigiMouse.move(moveX, moveY, 0);
    
    // 2. 누르고 있는 시간 랜덤화 (15ms ~ 45ms)
//    DigiMouse.delay(random(15, 46));
    DigiMouse.delay(random(30, 61));

    // 3. 클릭 해제 (뗌)
    DigiMouse.setButtons(0);
    
    // 4. 클릭 사이 대기 시간 동안에도 미세하게 움직임 유도
    // 다음 클릭까지 기다리는 시간을 쪼개서 마우스가 조금씩 흐르게 만듭니다.
    int waitTime = random(60, 150);
    int steps = waitTime / 20; 
    for(int i = 0; i < steps; i++) {
      // 대기 시간 중에도 80% 확률로 1픽셀씩 미세 이동
      if(random(0, 10) > 8) {
        DigiMouse.move(random(-1, 2), random(-1, 2), 0);
      }
      DigiMouse.delay(20); 
    }
      
  } else {
   /***** 기본 이동 모드 (수정됨) *****/
    DigiMouse.setButtons(0);
  // [수정 1] 실제 움직임이 있을 때만 move 명령 전송
//    if (moveX != 0 || moveY != 0) {
      DigiMouse.move(moveX, moveY, 0);
//    }
  // [수정 2] 리포트 빈도를 낮추기 위해 delay 증가 (20ms -> 50ms)
    DigiMouse.delay(30);
  }

}
