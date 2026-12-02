#include <stdio.h>
#include <unistd.h>
#include <string.h>


#define READ 0
#define WRITE 1

char *phrase = "Stuff this in your pipe and smoke it";

int main() {
    int fd[2];
    char message[100];
    pipe(fd);

    if(fork() == 0) {
        close(fd[READ]);
        write(fd[WRITE], phrase, strlen(phrase) + 1);
        close(fd[WRITE]);
    }

    else {
        close(fd[WRITE]);
        int bytesRead = read(fd[READ], message, 100);
        printf("Read %d bytes: %s \n", bytesRead, message);
        close(fd[READ]);
    }

}