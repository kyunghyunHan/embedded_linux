#include <stdint.h>
#include <stddef.h>          // NULL 정의
#include <errno.h>
#include <sys/ioctl.h>
#include <linux/i2c.h>
#include <linux/i2c-dev.h>

/*
 * fd      : I2C 디바이스를 열어서 얻은 FD
 * address : ADXL345의 I2C 장치 주소
 * axis    : 읽을 가속도 축 (0=X, 1=Y, 2=Z)
 * sample  : 읽은 가속도 값을 저장할 변수의 주소
 */
int adxl_read_axis(int fd, unsigned address, int axis, int *sample)
{
    /* 1. 잘못된 축 번호 또는 NULL 포인터 검사 */
    if (axis < 0 || axis > 2 || sample == NULL) {
        errno = EINVAL;
        return -1;
    }

    /* 2. ADXL345 내부에서 읽을 레지스터 주소 계산
     *
     * axis = 0 → 0x32 (X축)
     * axis = 1 → 0x34 (Y축)
     * axis = 2 → 0x36 (Z축)
     *
     * 각 축의 데이터는 2바이트로 구성되어 있다.
     */
    uint8_t reg = 0x32 + axis * 2;

    /* 3. 센서에서 읽은 2바이트를 저장할 배열
     *
     * data[0] : 하위 8비트
     * data[1] : 상위 8비트
     */
    uint8_t data[2];

    /* 4. I2C 통신 메시지 2개 설정 
 - Write: 레지스터의 주소를 전송하는 것. 측정값을 변경하지 않음.
 ADXL345 센서 내부의 레지스터 주소 포인터(Register Address Pointer)에 읽을 주소를 전달하
- Read: 레지스터에 저장된 측정값을 가져오는 것.
    
    */
    struct i2c_msg messages[2] = {
        {
            /* 첫 번째 메시지: Write */
            .addr = address,  // ADXL345 장치 주소
            .flags = 0,       // 쓰기 모드
            .len = 1,         // 1바이트 전송
            .buf = &reg       // 읽을 레지스터 주소 전송
        },
        {
            /* 두 번째 메시지: Read */
            .addr = address,  // 동일한 ADXL345 장치 주소
            .flags = I2C_M_RD,// 읽기 모드
            .len = 2,         // 연속된 레지스터에서 2바이트 읽기
            .buf = data       // 읽은 데이터를 배열에 저장
        }
    };

    /* 5. 두 메시지를 하나의 I2C 통신 요청으로 구성 */
    struct i2c_rdwr_ioctl_data transfer = {
        .msgs = messages,     // 실행할 메시지 배열
        .nmsgs = 2            // 메시지 개수
    };

    /* 6. 실제 I2C 통신 수행
     *
     * Linux 커널의 I2C 드라이버에 통신을 요청한다.
     *
     * 첫 번째: 센서에 읽을 레지스터 주소 전송
     * 두 번째: 해당 레지스터부터 2바이트 읽기
     *
     * 읽은 값은 data[0], data[1]에 저장된다.
     */
    int ret = ioctl(fd, I2C_RDWR, &transfer);

    /* 7. 시스템 호출 실패 확인 */
    if (ret < 0)
        return -1;

    /* 메시지 2개가 모두 정상적으로 처리되었는지 확인 */
    if (ret != 2) {
        errno = EIO;
        return -1;
    }

    /* 8. 상위 바이트와 하위 바이트를 결합
     *
     * data[1] << 8 : 상위 8비트를 왼쪽으로 이동
     * | data[0]    : 하위 8비트와 결합
     *
     * int16_t : 음수 가속도 값도 표현하기 위한 부호 있는 자료형
     *
     * 최종 결과를 호출자가 전달한 sample 변수에 저장한다.
     */
    *sample = (int16_t)((data[1] << 8) | data[0]);

    return 0;  // 정상적으로 센서 데이터 읽기 완료
}