#!/usr/bin/env bash

# ACT LED의 기존 설정을 보존하고 3초간 켭니다.
set -euo pipefail

LED_DIR="/sys/class/leds/ACT"
TRIGGER="$LED_DIR/trigger"
BRIGHTNESS="$LED_DIR/brightness"
MAX_BRIGHTNESS="$LED_DIR/max_brightness"

if [[ ! -r "$TRIGGER" || ! -w "$TRIGGER" || ! -r "$BRIGHTNESS" || ! -w "$BRIGHTNESS" || ! -r "$MAX_BRIGHTNESS" ]]; then
    printf '오류: ACT LED sysfs 속성에 접근할 수 없습니다. sudo로 실행하세요.\n' >&2
    exit 1
fi

trigger_line=$(<"$TRIGGER")
old_trigger=$(sed -n 's/.*\[\([^]]*\)\].*/\1/p' <<<"$trigger_line")
if [[ -z "$old_trigger" ]]; then
    printf '오류: 현재 ACT LED 트리거를 확인할 수 없습니다: %s\n' "$trigger_line" >&2
    exit 1
fi

old_brightness=$(<"$BRIGHTNESS")
max_brightness=$(<"$MAX_BRIGHTNESS")

restore_settings() {
    local exit_status=$?
    trap - EXIT INT TERM

    if ! printf '%s\n' none >"$TRIGGER"; then
        printf '오류: ACT LED 자동 트리거를 끄지 못해 밝기를 복원하지 못했습니다.\n' >&2
    elif ! printf '%s\n' "$old_brightness" >"$BRIGHTNESS"; then
        printf '오류: ACT LED 밝기를 복원하지 못했습니다.\n' >&2
    fi

    if ! printf '%s\n' "$old_trigger" >"$TRIGGER"; then
        printf '오류: ACT LED 트리거를 복원하지 못했습니다.\n' >&2
        exit_status=1
    fi

    exit "$exit_status"
}

trap restore_settings EXIT
trap 'exit 130' INT
trap 'exit 143' TERM

printf '%s\n' none >"$TRIGGER"
printf '%s\n' "$max_brightness" >"$BRIGHTNESS"
printf 'ACT LED를 3초간 켭니다. Ctrl+C로 중단할 수 있습니다.\n'
sleep 3
