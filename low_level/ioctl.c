#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ioctl.h>

int main(void)
{
    struct winsize ws;

    if(ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1) {
        perror("ioctl");
        return EXIT_FAILURE;
    }

    printf("rows = %u\n", ws.ws_row);
    printf("cols = %u\n", ws.ws_col);

    return EXIT_SUCCESS;
}