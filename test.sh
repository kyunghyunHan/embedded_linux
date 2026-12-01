mkdir -p ~/embedded-linux-labs
cd "$(mktemp -d ~/embedded-linux-labs/fork.XXXXXX)"

cat > fork_demo.c <<'EOF'
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void)
{
    pid_t child = fork();

    if (child < 0) {
        perror("fork");
        return 1;
    }

    if (child == 0) {
        printf("[자식] fork 반환값=%ld, 내 PID=%ld, 부모 PID=%ld\n",
               (long)child, (long)getpid(), (long)getppid());
        return 0;
    }

    if (waitpid(child, NULL, 0) == -1) {
        perror("waitpid");
        return 1;
    }

    printf("[부모] fork 반환값=%ld, 내 PID=%ld\n",
           (long)child, (long)getpid());
    return 0;
}
EOF

gcc -Wall -Wextra fork_demo.c -o fork_demo && ./fork_demo