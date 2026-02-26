# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## 프로젝트 개요

**DigiSpark (ATtiny85)** 기반 Arduino 스케치. `DigiMouse.h` 라이브러리를 사용하여 USB HID 마우스를 에뮬레이션한다.

### 현재 구현 상태

- **P0 버튼**: `INPUT_PULLUP`으로 오토클릭 ON/OFF 토글
- **P1 LED**: 클릭 모드 상태 표시 (ON=점등, OFF=소등), 기동 시 3회 깜빡임으로 준비 완료 알림
- **조이스틱**: P2 (`analogRead(1)`) X축, P5 (`analogRead(0)`) Y축 — 커서 상대 이동 (±5), P5는 저항 네트워크(10kΩ 풀업 + 10kΩ 직렬)로 ADC 범위 512~1023, 양축 데드존 적용
- **오토클릭**: 랜덤 지터(±1px), 랜덤 누름 시간(15~45ms), 랜덤 대기(60~150ms), 대기 중 미세 이동
- **랜덤 시드**: `analogRead(3)` (P3) 노이즈 활용

상위 디렉토리(`../AClicker.md`, `../AutoClick.md`)에 두 가지 참고 구현이 있다:
- **버튼 전용 방식**: 절대 좌표 이동 + 좌클릭 반복, P0 버튼으로 토글.
- **조이스틱 + 버튼 방식**: P2/P5에 PS2 아날로그 조이스틱으로 커서 이동, 조이스틱 버튼으로 오토클릭 토글, P1 LED 상태 표시, EEPROM에 클릭 속도 저장 및 USB 시리얼 설정 모드 지원.

## 빌드 및 업로드

- **IDE**: Arduino IDE
- **보드**: Digistump DigiSpark (ATtiny85) — 보드 매니저에서 선택 필요
- **보드 패키지 URL**: `http://digistump.com/package_digistump_index.json`
- **업로드 방법**: Arduino IDE에서 업로드 클릭 후, 안내에 따라 DigiSpark를 USB에 삽입 (micronucleus 부트로더 사용, 시리얼 포트 선택 불필요)

## ATtiny85 핀 배치

| 핀 | 기능 | 비고 |
|-----|------|------|
| P0 | Digital I/O, I2C SDA, ADC0 | 버튼 입력용 (INPUT_PULLUP) |
| P1 | PWM, 내장 LED, SPI MISO | 클릭 모드 상태 LED |
| P2 | ADC1, I2C SCL | 조이스틱 X축 아날로그 입력 |
| P3 | ADC3, USB D- | USB D- / randomSeed용 아날로그 읽기 |
| P4 | ADC2, USB D+, PWM | USB D+ 전용 (USB와 공유되므로 외부 회로 연결 금지) |
| P5 | ADC0, RESET | 조이스틱 Y축 아날로그 입력; 리셋 방지를 위해 풀업 저항 네트워크 필요 (10kΩ→5V + 10kΩ 직렬) |

## 주요 라이브러리 API (`DigiMouse.h`)

- `DigiMouse.begin()` — HID 마우스 초기화
- `DigiMouse.move(x, y, scroll)` — 상대 마우스 이동 (값 범위: -127~127)
- `DigiMouse.setButtons(mask)` — 버튼 상태 설정 (`D_MOUSE_LEFT`, 해제 시 `0`)
- `DigiMouse.delay(ms)` — USB 연결을 유지하면서 대기 (`begin()` 이후에는 `delay()` 대신 사용)
- `DigiMouse.update()` — 대기 없이 HID 연결 유지

## 안전장치 규칙

모든 스케치는 `DigiMouse.begin()` 전에 `delay(5000)`으로 시작한다. 이 5초 동안 보드를 뽑거나 재플래시할 수 있으므로 절대 제거하지 말 것.
