# DigiSpark ATtiny85 Hybrid Auto-Clicker

ATtiny85(DigiSpark) 보드와 PS2 조이스틱을 결합한 하드웨어 마우스 오토클리커 프로젝트입니다.
PC에 USB로 연결하면 HID 마우스 장치로 인식되며, 버튼 하나로 오토클릭을 ON/OFF할 수 있습니다.

---

## 주요 기능

- **버튼 토글**: P0 버튼으로 오토클릭 ON/OFF 전환, P1 LED로 현재 상태 표시
- **조이스틱 커서 이동**: PS2 아날로그 조이스틱으로 마우스 커서를 상대 이동 (±5px)
- **인간 유사 클릭 패턴**: 랜덤 지터(±1px), 랜덤 누름 시간(30~60ms), 랜덤 대기(60~150ms)
- **대기 중 미세 이동**: 클릭 사이 대기 시간에도 80% 확률로 1px 미세 이동으로 자연스러운 움직임 구현
- **데드존 적용**: 조이스틱 중립 위치에서 커서 흔들림 방지
- **5초 안전 딜레이**: 전원 인가 후 5초간 대기 — 문제 발생 시 재플래시 가능

---

## 하드웨어

### 준비물

| 부품 | 수량 |
|------|------|
| DigiSpark (ATtiny85) | 1 |
| PS2 조이스틱 모듈 | 1 |
| 저항 4.7kΩ | 1 |
| 저항 10kΩ | 2 |
| 점퍼 와이어 | 若干 |

### 배선

| 조이스틱 핀 | DigiSpark 핀 | 연결 방법 | 역할 |
|:---|:---|:---|:---|
| GND | GND | 직접 연결 | 접지 |
| +5V | 5V | 직접 연결 | 전원 |
| VRx (X축) | P2 (ADC1) | 직접 연결 | 마우스 가로 이동 |
| VRy (Y축) | P5 (ADC0) | 4.7kΩ 직렬 후 연결 | 마우스 세로 이동 |
| - | P5 ↔ 5V | 10kΩ 저항 (Pull-up) | P5 리셋 방지 분압 회로 |
| SW (버튼) | P0 | 직접 연결 | 오토클릭 ON/OFF 토글 |

> **주의**: P5는 ATtiny85의 RESET 핀과 공유됩니다. 반드시 저항 분압 회로를 구성해야 보드 리셋이 방지됩니다.

### ATtiny85 핀 배치

| 핀 | 역할 | 비고 |
|:---:|:---|:---|
| P0 | 버튼 입력 (INPUT_PULLUP) | 오토클릭 ON/OFF 토글 |
| P1 | 내장 LED | 클릭 모드 상태 표시 |
| P2 | 조이스틱 X축 (ADC1) | 마우스 좌우 이동 |
| P3 | 랜덤 시드 (ADC3) | 아날로그 노이즈 활용 |
| P4 | USB D+ | USB 전용, 외부 연결 금지 |
| P5 | 조이스틱 Y축 (ADC0) | RESET 핀 겸용, 풀업 회로 필수 |

---

## 소프트웨어 요구사항

- [Arduino IDE](https://www.arduino.cc/en/software)
- Digistump DigiSpark 보드 패키지
- `DigiMouse` 라이브러리 (Digistump 패키지에 포함)

### 보드 패키지 설치

1. Arduino IDE → 파일 → 환경설정
2. 추가 보드 관리자 URL에 아래 주소 입력:
   ```
   http://digistump.com/package_digistump_index.json
   ```
3. 툴 → 보드 → 보드 관리자 → `Digistump AVR Boards` 설치
4. 툴 → 보드 → **Digistump DigiSpark (Default - 16.5mhz)** 선택

---

## 업로드 방법

DigiSpark는 시리얼 포트를 사용하지 않고 micronucleus 부트로더로 업로드합니다.

1. Arduino IDE에서 업로드 버튼 클릭
2. 콘솔에 `Plug in device now...` 메시지가 표시되면 DigiSpark를 USB에 삽입
3. 업로드 완료 후 자동으로 실행됨

> Windows의 경우 Digistump 드라이버 설치가 필요할 수 있습니다.

---

## 동작 방법

1. DigiSpark를 USB에 꽂으면 **5초 대기** 후 초기화
2. 초기화 완료 시 **LED 3회 깜빡임**
3. **조이스틱**: 커서를 원하는 방향으로 이동 (중립 위치는 데드존 처리)
4. **버튼(P0) 누름**: 오토클릭 ON → LED 점등, 다시 누르면 OFF → LED 소등

---

## 코드 동작 원리

```
[초기화]
delay(5000) → DigiMouse.begin() → LED 3회 깜빡임

[메인 루프]
버튼 엣지 감지 (High→Low) → isClicking 토글

if isClicking:
    랜덤 지터 추가 (+/-1px)
    마우스 버튼 누름 → 30~60ms 대기 → 버튼 해제
    60~150ms 대기 중 미세 이동 (80% 확률)
else:
    조이스틱 값 읽기 → 데드존 처리 → 커서 이동
```

---

## 라이브러리 API 참고

| 함수 | 설명 |
|:---|:---|
| `DigiMouse.begin()` | HID 마우스 초기화 |
| `DigiMouse.move(x, y, scroll)` | 상대 커서 이동 (-127 ~ 127) |
| `DigiMouse.setButtons(mask)` | 버튼 상태 설정 (좌클릭: `1<<0`, 해제: `0`) |
| `DigiMouse.delay(ms)` | USB 연결 유지하며 대기 (`delay()` 대신 사용) |
| `DigiMouse.update()` | 대기 없이 HID 연결 유지 |

---

## 주의사항

- `DigiMouse.begin()` 이후에는 반드시 `DigiMouse.delay()`를 사용 (`delay()` 사용 시 USB 연결 끊김)
- P4는 USB D+ 전용 핀이므로 외부 회로 연결 절대 금지
- P5(RESET)에 저항 분압 회로 없이 직접 연결하면 보드가 리셋될 수 있음

---

## 라이선스

MIT License
