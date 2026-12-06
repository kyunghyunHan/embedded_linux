#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/socket.h>

int main(void)
{
    int sock_fd[2];
    int status;
    char buf[] = "Hello World";
    char line[BUFSIZ];

    if (socketpair(AF_LOCAL, SOCK_STREAM, 0, sock_fd) == -1) {
        perror("socketpair()");
        return 1;
    }

    printf("socket 1 : %d\n", sock_fd[0]);
    printf("socket 2 : %d\n", sock_fd[1]);
    fflush(stdout);

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork()");
        close(sock_fd[0]);
        close(sock_fd[1]);
        return 1;
    }

    if (pid == 0) {
        /* 자식은 sock_fd[0]에 쓴다. */
        close(sock_fd[1]);

        if (write(sock_fd[0], buf, strlen(buf) + 1) == -1) {
            perror("write()");
            close(sock_fd[0]);
            return 1;
        }

        printf("Data send : %s\n", buf);
        close(sock_fd[0]);
    } else {
        /* 부모는 자식이 종료한 뒤 sock_fd[1]에서 읽는다. */
        close(sock_fd[0]);

        if (waitpid(pid, &status, 0) == -1) {
            perror("waitpid()");
            close(sock_fd[1]);
            return 1;
        }
        if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
            close(sock_fd[1]);
            return 1;
        }

        ssize_t count = read(sock_fd[1], line, sizeof(line) - 1);
        if (count < 0) {
            perror("read()");
            close(sock_fd[1]);
            return 1;
        }

        line[count] = '\0';
        printf("Received data : %s\n", line);
        close(sock_fd[1]);
    }

    return 0;
}