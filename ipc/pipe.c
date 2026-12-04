#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void)
{
    int pfd[2];         /* 파이프의 읽기 FD와 쓰기 FD를 담는 배열 */
    char line[BUFSIZ];  /* 부모가 파이프에서 읽은 데이터를 담는 버퍼 */

    /* 부모가 먼저 파이프를 만든다. pfd[0]은 읽기용, pfd[1]은 쓰기용이다. */
    if (pipe(pfd) == -1) {
        perror("pipe");
        return 1;
    }

    /* fork() 후에는 부모와 자식이 파이프의 양쪽 FD를 각각 갖고 있다. */
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return 1;
    }

    /* fork()의 반환값이 0이면 자식이다. */
    if (pid == 0) {
        close(pfd[0]);  /* 자식은 쓰기만 하므로 자기 읽기 FD를 닫는다. */

        /* 자식의 표준 출력(FD 1)을 파이프 쓰기 쪽에 연결한다. */
        if (dup2(pfd[1], STDOUT_FILENO) == -1) {
            perror("dup2");
            _exit(1);
        }

        /* 이제 FD 1로 쓸 수 있으므로, 별도의 쓰기 FD는 닫는다. */
        if (pfd[1] != STDOUT_FILENO)
            close(pfd[1]);

        /* 자식이 date로 바뀐다. date가 FD 1에 쓰면 파이프로 들어간다. */
        execl("/bin/date", "date", (char *)NULL);

        /* execl()이 실패했을 때만 이 줄에 도달한다. */
        perror("execl");
        _exit(127);
    }

    /* 여기부터는 부모다. 자기 쓰기 FD를 닫아야 나중에 EOF를 받을 수 있다. */
    close(pfd[1]);

    ssize_t nread;

    /* read()의 결과는 읽은 바이트 수다. 0은 EOF, -1은 오류다. */
    while ((nread = read(pfd[0], line, sizeof line)) > 0) {
        /* 부모의 표준 출력은 그대로이므로 읽은 만큼 화면에 출력한다. */
        fwrite(line, 1, (size_t)nread, stdout);
    }
    if (nread == -1)
        perror("read");

    close(pfd[0]);  /* 다 읽었으므로 부모의 읽기 FD를 닫는다. */

    /* 자식이 종료할 때까지 기다리고 종료 상태를 받는다. */
    int status;
    if (waitpid(pid, &status, 0) == -1) {
        perror("waitpid");
        return 1;
    }

    /* 읽기 오류가 있거나, 자식이 종료 코드 0으로 끝나지 않으면 1을 반환한다. */
    return nread == -1 || !WIFEXITED(status) || WEXITSTATUS(status) != 0;
}