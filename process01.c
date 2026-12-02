#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void)
{
    pid_t child = fork();

    if (child == -1) {
        perror("fork");
        return 1;
    }

    if (child == 0) {
        printf("[child] PID=%ld, PPID=%ld\n",
               (long)getpid(), (long)getppid());
        return 7;
    }

    int status;
    if (waitpid(child, &status, 0) == -1) {
        perror("waitpid");
        return 1;
    }

    if (WIFEXITED(status)) {
        printf("[parent] PID=%ld, child_PID=%ld, child_exit=%d\n",
               (long)getpid(), (long)child, WEXITSTATUS(status));
    }

    return 0;
}