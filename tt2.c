#include "display.h"
#include <stdint.h>
#include <unistd.h>
#include <errno.h>

#define LCD_RS 0x01     // Register Select
#define LCD_EN 0x04     // Enable
#define LCD_BL 0x08     // Backlight


/* 1. I2C를 통해 LCD 모듈에 1바이트 전송 */
static int lcd_write(int fd, uint8_t data)
{
    // Linux write()를 사용해 I2C 장치에 데이터 전송
    ssize_t ret = write(fd, &data, 1);

    if (ret != 1) {
        if (ret >= 0)
            errno = EIO;
        return -1;
    }

    return 0;
}


/* 2. LCD에 4비트 데이터 전송 */
static int lcd_write_nibble(int fd, uint8_t data)
{
    // 백라이트 활성화
    data |= LCD_BL;

    // LCD 데이터 핀 설정
    if (lcd_write(fd, data) < 0)
        return -1;

    // Enable HIGH
    if (lcd_write(fd, data | LCD_EN) < 0)
        return -1;

    // Enable LOW: LCD가 데이터를 받아들인다.
    if (lcd_write(fd, data & ~LCD_EN) < 0)
        return -1;

    usleep(50);

    return 0;
}


/* 3. 8비트 데이터를 4비트씩 나누어 전송 */
static int lcd_send(int fd, uint8_t value, uint8_t mode)
{
    // 상위 4비트 전송
    if (lcd_write_nibble(fd, (value & 0xF0) | mode) < 0)
        return -1;

    // 하위 4비트 전송
    if (lcd_write_nibble(fd, ((value << 4) & 0xF0) | mode) < 0)
        return -1;

    return 0;
}


/* 4. LCD 커서 위치 설정 */
static int lcd_set_cursor(int fd, int row, int col)
{
    // LCD1602의 DDRAM 주소
    uint8_t address = (row == 0 ? 0x00 : 0x40) + col;

    // RS = 0 : LCD 제어 명령 전송
    return lcd_send(fd, 0x80 | address, 0);
}


/* 5. LCD에 문자 데이터 출력 */
static int lcd_write_char(int fd, uint8_t character)
{
    // RS = 1 : LCD 문자 데이터 전송
    return lcd_send(fd, character, LCD_RS);
}


/* 6. 게임 화면 데이터를 LCD 두 개에 출력
 *
 * lcd    : 왼쪽, 오른쪽 LCD 장치 배열
 * screen : 게임 화면 데이터 배열
 *
 * 예시 배치: LCD 두 개에 화면의 열을 나누어 출력
 */
int lcd_render(Display lcd[LCD_COUNT],
               uint8_t screen[HEIGHT][WIDTH])
{
    for (int i = 0; i < LCD_COUNT; i++) {

        for (int row = 0; row < 2; row++) {

            // LCD 출력 시작 위치 설정
            if (lcd_set_cursor(lcd[i].fd, row, 0) < 0)
                return -1;

            for (int col = 0; col < WIDTH / LCD_COUNT; col++) {

                // 해당 LCD에 표시할 화면 데이터 가져오기
                uint8_t character =
                    screen[row][i * (WIDTH / LCD_COUNT) + col];

                // LCD에 문자 데이터 쓰기
                if (lcd_write_char(lcd[i].fd, character) < 0)
                    return -1;
            }
        }
    }

    return 0;
}