#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int x = 10;

int main(void)
{
    pid_t pid = fork();

    if (pid == -1)
        return 1;

    if (pid == 0) {
        x = 20;
        printf("Child  : x = %d, addr = %p\n",
               x, (void *)&x);
    } else {
        wait(NULL);
        printf("Parent : x = %d, addr = %p\n",
               x, (void *)&x);
    }

    return 0;
}