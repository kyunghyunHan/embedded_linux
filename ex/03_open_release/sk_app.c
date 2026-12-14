#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main(void) 
{
    int fd;

    fd = open("/dev/sk_dev", O_RDWR);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    printf("Opened /dev/sk_dev with fd=%d\n", fd);

    for(;;){
        sleep(1);
        printf(".");
    }

    close(fd);
    return 0;
}
