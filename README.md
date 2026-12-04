# Raspberry Pi 4 임베디드 리눅스 실습

맥북에서 Raspberry Pi 4로 SSH 접속한 뒤 `hyun@hyun:~ $` 셸에서 실행합니다. 스크립트를 Pi의 홈 디렉터리에 복사한 다음 실행 권한을 설정하세요.

```bash
chmod +x act_led.sh uart_status.sh uart_send.sh
```

## 실습 파일 구성

- `signal/`: 시그널 송수신, 알람, 타임아웃 실습 (`signal*.c`, `send.c`, `alarm*.c`, `timeout.c`, `sleeping*.c`, `test.c`, `usagi.c`)
- `process/`: 프로세스, 스레드, 파이프 실습 (`process*.c`, `test.sh`)

기존 실행 파일도 해당 폴더에 함께 보관합니다. 각 폴더로 이동한 뒤 컴파일하고 실행하세요.

```bash
cd signal
gcc signal.c -o signal
./signal
```

## ACT LED 켜기

초록색 ACT LED의 기존 트리거와 밝기를 저장하고, 자동 트리거를 끈 뒤 최대 밝기로 3초간 켭니다. 정상 종료와 Ctrl+C 모두 기존 값을 복원합니다. sysfs 쓰기 권한을 위해 `sudo`로 실행합니다.

```bash
sudo ./act_led.sh
```

## UART 설정 확인 및 활성화

UART 장치가 실제 문자 장치인지 확인하고 연결된 장치 이름을 출력합니다.

```bash
./uart_status.sh
```

`/dev/serial0`이 없으면 Pi에서 다음 순서로 UART를 활성화하세요.

1. `sudo raspi-config`
2. **Interface Options** → **Serial Port**
3. 로그인 셸 접근 질문에 **No**
4. 시리얼 하드웨어 활성화 질문에 **Yes**
5. 설정을 마친 뒤 재부팅

```bash
sudo reboot
```

재부팅 후 `./uart_status.sh`로 다시 확인합니다.

## UART 문자열 송신

`/dev/serial0`이 문자 장치인지 확인한 뒤 115200 baud, 8N1, 흐름 제어 없음으로 설정하고 문자열을 보냅니다. 장치가 없거나 `stty` 설정이 실패하면 송신하지 않습니다.

```bash
sudo ./uart_send.sh
```

현재 UART 송신 실습은 `/dev/serial0`이 없어 실제 송신을 확인하지 못한 상태입니다. 성공한 실습으로 간주하지 마세요.

### FT232R 배선 및 맥북 설정

```text
Raspberry Pi 4                 FT232R
물리 핀 8 (GPIO14 / TX)  ---->  RXD
물리 핀 6 (GND)           ----  GND

3.3V UART 로직 사용
VCC는 연결하지 않음
```

맥북의 CoolTerm을 **115200, 8N1, 흐름 제어 없음**으로 설정합니다. Pi의 TX만 FT232R RXD로 연결하는 단방향 송신 실습입니다.

## 커널 인터페이스 참고

LED 스크립트는 `/sys/class/leds/ACT`의 속성 파일에 쓰고, UART 스크립트는 `/dev/serial0` 문자 장치에 씁니다. 인터페이스는 다르지만 두 경우 모두 사용자 공간의 `write()` 요청이 커널로 전달되어 해당 커널 드라이버/하위 계층에서 처리됩니다.


## mutex