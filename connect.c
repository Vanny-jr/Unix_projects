#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define READ 0
#define WRITE 1

int main(int argc, char *argv[]) {
    int fd[2];
    pipe(fd);

    if (argc != 3) {
    fprintf(stderr, "Usage: %s <command1> <command2>\n", argv[0]);
    return 1;
    }

    if (fork() != 0) {
        close(fd[READ]);
        dup2(fd[WRITE], 1);
        close(fd[WRITE]);
        execlp(argv[1], argv[1], NULL);
        perror("connect");
    }

    else {
        close(fd[WRITE]);
        dup2(fd[READ], 0);
        close(fd[READ]);
        execlp(argv[2], argv[2], NULL);
        perror("connect");
    }
}