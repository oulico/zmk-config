---
name: zmk-power-ble-config
description: ZMK 전원 절약 및 BLE 응답성 최적화 설정 목록. Skeletyl/Cygnus 공통 적용.
tags: [zmk, ble, power, battery, latency, config]
timestamp: 2026-07-06
---

## 적용 대상

Skeletyl, Cygnus 양쪽 모두 동일한 설정을 사용한다.
한쪽만 수정할 경우 반드시 다른 쪽에도 동기화할 것.

## 전원 절약

```ini
CONFIG_BT_CTLR_TX_PWR_0=y          # TX 출력 0dBm (기본값). PLUS_8은 책상 거리엔 불필요하고 배터리 낭비.
CONFIG_ZMK_SLEEP=y                  # 딥슬립 활성화
CONFIG_ZMK_IDLE_TIMEOUT=60000       # 60초 무입력 → idle (디스플레이/LED off)
CONFIG_ZMK_IDLE_SLEEP_TIMEOUT=300000 # 5분 무입력 → 딥슬립 (BLE 끊김, ~20uA)
CONFIG_ZMK_BATTERY_REPORT_INTERVAL=300  # 배터리 레벨 5분마다 폴링 (기본 60s → BLE 트래픽 감소)
```

## BLE 응답성 (지연 최소화)

```ini
CONFIG_BT_PERIPHERAL_PREF_MIN_INT=6   # 연결 인터벌 최소 7.5ms
CONFIG_BT_PERIPHERAL_PREF_MAX_INT=6   # 연결 인터벌 최대 7.5ms (고정)
CONFIG_BT_PERIPHERAL_PREF_LATENCY=0   # slave latency 0 = 매 인터벌마다 즉시 응답
CONFIG_BT_PERIPHERAL_PREF_TIMEOUT=400 # 연결 타임아웃 4초
```

**LATENCY=0 의 효과**: 기본값(30)은 최대 225ms 지연을 유발한다. 0으로 설정하면 최대 7.5ms로 줄어든다.
배터리 소모가 소폭 증가하지만 타이핑 응답성이 크게 개선된다.

## 연결 안정성

```ini
CONFIG_BT_GATT_ENFORCE_SUBSCRIPTION=n
CONFIG_BT_CTLR_PHY_2M=n
CONFIG_ZMK_BLE_PASSKEY_ENTRY=y
```

## 설정 저장

```ini
CONFIG_ZMK_SETTINGS_SAVE_DEBOUNCE=30000  # 설정 변경 후 30초 디바운스 후 플래시 저장
```

## ZMK Studio

```ini
CONFIG_ZMK_STUDIO=y  # USB 연결 후 studio.zmk.dev 에서 실시간 키맵 편집
```

build.yaml에도 `snippet: studio-rpc-usb-uart` 필요.

## 좌우 분리 설정

Central(왼쪽)에만 추가:
```ini
CONFIG_BT_MAX_CONN=6
CONFIG_BT_MAX_PAIRED=6
CONFIG_ZMK_SPLIT_BLE_CENTRAL_PERIPHERALS=1
CONFIG_ZMK_SPLIT_BLE_CENTRAL_BATTERY_LEVEL_PROXY=y
CONFIG_ZMK_SPLIT_BLE_CENTRAL_BATTERY_LEVEL_FETCHING=y
```

Peripheral(오른쪽)에만 추가:
```ini
CONFIG_BT_MAX_CONN=1
CONFIG_BT_MAX_PAIRED=1
```

## 연결 끊김 대응 (2026-12-11 진단)

macOS 로그(`log show --predicate 'subsystem BEGINSWITH "com.apple.bluetooth"'`)에서
끊김 사유 `reason 708` = HCI 0x08 (supervision timeout). RSSI -40~-50dBm, 패킷 실패 0 → RF 문제 아님.
Mac은 즉시 재연결을 시도했으나 키보드가 광고를 하지 않아 전원 재투입 전까지 복구 불가 → **좌측 MCU 정지(halt)**.

```ini
CONFIG_CLOCK_CONTROL_NRF_K32SRC_RC=y  # 클론 보드의 32kHz 크리스털 불량 대비, 내부 RC 사용
```

- `src/fatal_reboot.c`: Zephyr 기본 fatal handler는 시스템을 멈춘다(halt). 재부팅하도록 오버라이드해서
  크래시가 나도 1~2초 뒤 자동 재연결되게 함. ZMK의 Zephyr v4.1에는 `CONFIG_RESET_ON_FATAL_ERROR`가 없다.
- 딥슬립 진입 시에도 ZMK는 연결을 정상 종료하지 않으므로 Mac에는 같은 `reason 708`로 남는다.
  마지막 입력으로부터 정확히 sleep timeout 뒤에 끊겼다면 정상 딥슬립이다.
- Mac은 연결 간격을 15ms, supervision timeout 720ms로 강제한다. `PREF_MIN/MAX_INT=6`(7.5ms) 요청은 무시된다.

## 관련 문서

- [ZMK HRM 튜닝](./zmk-hrm-tuning.md)
- [Nice!Nano 부트로더 진입법](./nicenano-bootloader.md)
