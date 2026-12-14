#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>

#define DEVICE_NAME "/dev/sk_dev"
#define SK_BUF_SIZE 128

#define SK_IOCTL_MAGIC 'S'
#define SK_IOCTL_HELLO _IO(SK_IOCTL_MAGIC, 0)
#define SK_IOCTL_SET   _IOW(SK_IOCTL_MAGIC, 1, char *)
#define SK_IOCTL_GET   _IOR(SK_IOCTL_MAGIC, 2, char *)

static void usage(const char *prog)
{
    printf("Usage:\n");
    printf("  %s 1                # ioctl HELLO\n", prog);
    printf("  %s 2 <msg>          # ioctl SET message\n", prog);
    printf("  %s 3                # ioctl GET message\n", prog);
}

int main(int argc, char *argv[])
{
    int fd;
    int cmd;

    if (argc < 2) {
        usage(argv[0]);
        return 1;
    }

    cmd = atoi(argv[1]);

    fd = open(DEVICE_NAME, O_RDWR);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    if (cmd == 1) {
        /* HELLO */
        if (ioctl(fd, SK_IOCTL_HELLO) < 0) {
            perror("ioctl HELLO");
        } else {
            printf("ioctl HELLO sent\n");
        }

    } else if (cmd == 2) {
        /* SET message */
        if (argc < 3) {
            printf("Error: message required for command 2\n");
            usage(argv[0]);
            close(fd);
            return 1;
        }

        char buf[SK_BUF_SIZE];
        /* argv[2]를 버퍼에 복사 */
        strncpy(buf, argv[2], SK_BUF_SIZE - 1);
        buf[SK_BUF_SIZE - 1] = '\0';

        if (ioctl(fd, SK_IOCTL_SET, buf) < 0) {
            perror("ioctl SET");
        } else {
            printf("ioctl SET: \"%s\"\n", buf);
        }

    } else if (cmd == 3) {
        /* GET message */
        char buf[SK_BUF_SIZE] = {0};

        if (ioctl(fd, SK_IOCTL_GET, buf) < 0) {
            perror("ioctl GET");
        } else {
            printf("ioctl GET: \"%s\"\n", buf);
        }

    } else {
        printf("Unknown command: %d\n", cmd);
        usage(argv[0]);
    }

    close(fd);
    return 0;
}