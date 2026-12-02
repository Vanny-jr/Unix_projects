#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>

int main() {
    int sock_fd;
    struct sockaddr_un server_addr;

    char buffer[100];

    //Create unnamed unix stream
    sock_fd = socket(AF_UNIX, SOCK_STREAM, 0);

    // Fill server's address and connect
    server_addr.sun_family = AF_UNIX;
    strcpy(server_addr.sun_path, "my_socket");

    // Connect to server
    if (connect(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Connect failed (is the server running ?)");
        exit(1);
    }

    // chat
    char *msg = "Hi server, this is the client";
    write(sock_fd, msg, strlen(msg) + 1);

    read(sock_fd, buffer, sizeof(buffer));
    printf("Client received: %s\n", buffer);

    // Close socket
    close(sock_fd);
    return 0;
}