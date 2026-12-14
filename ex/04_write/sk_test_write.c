#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/sysmacros.h>

int main(void)
{
    int fd;
    const char *msg = "Hello from user!";
    int major = 236;    // 커널모듈에서 할당받은 major 번호 
    int minor = 0;

    dev_t dev = makedev(major, minor);

    // 기존에 파일이 존재한다면 지우고 새로 생성(sudo 실행 필요)
    unlink("/dev/sk_dev");
    if (mknod("/dev/sk_dev", S_IFCHR | 0666, dev) < 0) {
        perror("mknod");
        return -1;
    }
    chmod("/dev/sk_dev", 0666);

    printf("/dev/sk_dev created: major=%d minor=%d\n", major, minor);    

    fd = open("/dev/sk_dev", O_WRONLY);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    if (write(fd, msg, strlen(msg)) < 0) {
        perror("write");
        close(fd);
        return 1;
    }

    printf("Message written to /dev/sk_dev\n");

    close(fd);
    return 0;
}
