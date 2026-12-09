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

## 루트 Makefile로 예제 실행

저장소 루트에서 실행하면 필요한 C 파일을 자동으로 컴파일한 뒤 실행합니다.
실행 파일은 `build/ex/`, `build/low_level/`, `build/fork/`에 생성하며, 소스를 수정하면 다시 컴파일합니다.

```bash
make                  # 명령 목록
make ex13-run         # 파이프 쓰기/읽기
make ex14-run         # 부모/자식 프로세스 간 파이프
make ex15-run         # popen으로 현재 디렉터리 목록 출력
make ex15-run ARGS=ex # 다른 디렉터리를 인자로 전달
make ex13             # 실행 없이 컴파일만
make low_level        # low_level/*.c 컴파일
make low_level-run    # open 예제 실행 (루트에 test.txt 필요)
make cow              # fork/cow.c 컴파일
make cow-run          # 부모/자식의 변수 값과 주소 출력
make clean            # 빌드 결과와 예제 FIFO 삭제 (실행을 종료한 뒤 사용)
```

EX16은 터미널 두 개에서 각각 실행합니다. 읽기는 쓰기 프로세스가 연결될 때까지 기다립니다.

```bash
# 터미널 1
make ex16-run
# 터미널 2
make ex16-write-run ARGS=hello
```

EX17도 두 터미널에서 `make ex17-run`과 `make ex17-write-run ARGS=hello`를
실행합니다. 읽기를 종료하려면 쓰기 터미널에서 `make ex17-write-run ARGS=exit`를 실행하세요.
`ex16-read-run`, `ex17-read-run`으로 읽기를 명시할 수도 있습니다.

EX18 메시지 큐 예제는 다음 순서로 실행합니다.

```bash
make ex18-run                       # 메시지 전송
make ex18-recv-run ARGS=1            # 타입 1 메시지 수신
make ex18-ctl-run ARGS=IPC_STAT      # 큐 상태 확인
make ex18-ctl-run ARGS=IPC_RMID      # 실습 후 큐 삭제
```

`low_level-run`은 저장소 루트의 `test.txt`를 읽기 전용으로 엽니다. 실행 전에
`touch test.txt`로 파일을 준비하세요.

EX19~EX22는 루트에서 한꺼번에 빌드하거나 각 예제 폴더에서 빌드할 수 있습니다.

```bash
make ex19 ex20 ex21 ex22   # build/ex/ 아래에 실행 파일 생성
cd ex/EX20_sem
make                      # 현재 예제 폴더에 semctl, rw 생성
./semctl SETVAL            # 잠금 초기화 후 rw 실행
./rw
./semctl IPC_RMID          # 실습 종료 후 세마포어 삭제
```

EX21은 `./shmput`을 시작한 뒤 다른 터미널에서 같은 폴더의 `./shmget`을 실행합니다.
EX22는 먼저 `./semctl SETVAL`로 초기화한 뒤 같은 순서로 실행합니다.
종료 후 `./shmctl IPC_RMID`로 공유 메모리를 삭제하고, EX22는 `./semctl IPC_RMID`도 실행합니다.
EX20/22의 세마포어 키와 EX21/22의 공유 메모리 키가 같으므로 각 실험은 따로 실행하세요.

`make all`은 EX13~EX22, `low_level`, `cow`를 모두 컴파일합니다. EX18의 `msgctl.c`는 Linux 전용
구조체 필드를 사용하므로 전체 빌드와 큐 관리 명령은 Raspberry Pi/Linux에서 실행하세요.
컴파일러와 옵션은 `make ex13 CC=gcc CFLAGS='-Wall -g'`처럼 지정할 수 있습니다.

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
