#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int ret;

    ret = remove("test.txt");

    if(ret == -1) {
        perror("remove");
        return EXIT_FAILURE;
    }

    printf("File removed\n");

    return EXIT_SUCCESS;
}