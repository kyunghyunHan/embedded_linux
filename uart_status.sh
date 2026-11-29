#!/usr/bin/env bash

# UART 별칭의 장치 종류와 부트 설정을 확인합니다.
set -euo pipefail

DEVICE="/dev/serial0"

show_boot_setting() {
    local found_config=0
    local found_setting=0
    local config

    for config in /boot/firmware/config.txt /boot/config.txt; do
        if [[ -r "$config" ]]; then
            found_config=1
            printf '부트 설정 파일: %s\n' "$config"
            if grep -nE '^[[:space:]]*enable_uart[[:space:]]*=' "$config"; then
                found_setting=1
            fi
        fi
    done

    if [[ "$found_config" -eq 0 ]]; then
        printf '부트 설정 파일을 읽지 못했습니다 (/boot/firmware/config.txt 또는 /boot/config.txt).\n'
    elif [[ "$found_setting" -eq 0 ]]; then
        printf '설정 파일에서 enable_uart 항목을 찾지 못했습니다.\n'
    fi

    printf '필요하면 sudo raspi-config → Interface Options → Serial Port에서 로그인 셸은 No, 시리얼 하드웨어는 Yes로 설정하고 재부팅하세요.\n'
}

if [[ -c "$DEVICE" ]]; then
    connected_device=$(readlink -f "$DEVICE")
    printf 'UART 문자 장치 확인됨: %s -> %s\n' "$DEVICE" "$connected_device"
    exit 0
fi

printf '오류: %s가 없거나 실제 문자 장치가 아닙니다.\n' "$DEVICE" >&2
show_boot_setting
exit 1
