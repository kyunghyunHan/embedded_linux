#include <stdio.h>
#include <unistd.h>

int main(int argc, char **argv)
{
    printf("PID=%ld argc=%d\n", (long)getpid(), argc);

    for (int i = 0; i < argc; i++)
        printf("argv[%d]=<%s>\n", i, argv[i]);

    fflush(stdout);
    sleep(60);
    return 0;
}