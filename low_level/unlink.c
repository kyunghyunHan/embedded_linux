#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
    int ret;

    ret = unlink("test.txt");

    if(ret == -1) {
        perror("unlink");
        return EXIT_FAILURE;
    }

    printf("File deleted\n");

    return EXIT_SUCCESS;
}