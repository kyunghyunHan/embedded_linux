#!/usr/bin/env bash

# UART가 문자 장치임을 확인한 후에만 설정하고 문자열을 전송합니다.
set -euo pipefail

DEVICE="/dev/serial0"
MESSAGE="Hello UART from Raspberry Pi"

if [[ ! -c "$DEVICE" ]]; then
    printf '오류: %s가 없거나 실제 문자 장치가 아닙니다. 파일을 만들지 않고 송신을 중단합니다.\n' "$DEVICE" >&2
    exit 1
fi

if ! stty -F "$DEVICE" 115200 cs8 -cstopb -parenb -ixon -ixoff -crtscts raw -echo; then
    printf '오류: %s를 115200 8N1, 흐름 제어 없음으로 설정하지 못했습니다. 송신하지 않습니다.\n' "$DEVICE" >&2
    exit 1
fi

if [[ ! -c "$DEVICE" ]]; then
    printf '오류: 설정 후 %s가 문자 장치가 아닙니다. 송신하지 않습니다.\n' "$DEVICE" >&2
    exit 1
fi

if ! printf '%s\r\n' "$MESSAGE" >"$DEVICE"; then
    printf '오류: %s로 문자열을 쓰지 못했습니다.\n' "$DEVICE" >&2
    exit 1
fi

printf '문자열을 %s에 기록했습니다. 실제 수신 여부는 상대 장치에서 확인하세요.\n' "$DEVICE"
