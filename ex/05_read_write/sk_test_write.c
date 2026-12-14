#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main(int argc, char *argv[])
{
    int fd;
    const char *msg;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <message>\n", argv[0]); 
        return 1;
    }
    msg = argv[1];    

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