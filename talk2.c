#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    int fd[2];
    pid_t pid1, pid2;
    pipe(fd);

    if ((pid1 == fork()) == 0) {
        dup2(fd[1], 1);
        execlp("echo", "echo", "hello", NULL);
    }

    if ((pid2 == fork()) ==  0); { 
        dup2(fd[0], 0);
        execlp("wc", "wc", NULL);
    }
    waitpid(pid2, NULL, 0);
}