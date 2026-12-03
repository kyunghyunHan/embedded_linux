#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void)
{
    int fd[2];

    /* 파이프 생성. fd[0]은 읽기, fd[1]은 쓰기. */
    if (pipe(fd) == -1) {
        perror("pipe");
        return 1;
    }

    /* 자식을 만들면 부모와 자식이 같은 파이프를 참조한다. */
    pid_t child = fork();
    if (child == -1) {
        perror("fork");
        return 1;
    }

    if (child == 0) {
        close(fd[0]);  /* 자식은 쓰기 쪽만 사용한다. */

        /* 파이프에 문자 'A'를 1바이트 쓴다. */
        if (write(fd[1], "A", 1) == -1) {
            perror("write");
            return 1;
        }

        close(fd[1]);
        return 0;
    }

    close(fd[1]);  /* 부모는 읽기 쪽만 사용한다. */

    char value;
    /* 최대 1바이트를 읽어 value에 저장한다. count는 읽은 바이트 수다. */
    ssize_t count = read(fd[0], &value, 1);
    if (count == 1) {
        printf("[parent] 자식에게 받은 문자: %c\n", value);
    } else if (count == -1) {
        perror("read");
    } else {
        /* 0은 읽을 데이터가 없고 쓰기 쪽이 모두 닫혔다는 뜻이다. */
        puts("[parent] 파이프가 닫힘. 받은 문자 없음");
    }

    close(fd[0]);

    /* 자식이 종료할 때까지 기다리고 종료 상태를 회수한다. */
    if (waitpid(child, NULL, 0) == -1) {
        perror("waitpid");
        return 1;
    }

    return count == 1 ? 0 : 1;
}

