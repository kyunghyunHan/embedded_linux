#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

#define BUF_SIZE 128

int main(void)
{
    int fd;
    char read_buf[BUF_SIZE]; 
    ssize_t n;

    fd = open("/dev/sk_dev", O_RDWR);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    // read
    n = read(fd, read_buf, sizeof(read_buf) - 1);
    if (n < 0) {
        perror("read");
        close(fd);
        return 1;
    }

    read_buf[n] = '\0';
    printf("Read from /dev/sk_dev: %s\n", read_buf);

    close(fd);
    return 0;
}
