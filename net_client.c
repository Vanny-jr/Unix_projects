#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sock_fd;
    struct sockaddr_in server_addr;
    char buffer[100];

    // Create and Internet socket
    sock_fd = socket(AF_INET, SOCK_STREAM, 0);


    // Target localhost and port 8080
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to server
    if (connect(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Coonect failed");
        exit(1);
    }

    // CHAT
    char *msg = "Hello across the network";
    write(sock_fd, msg, strlen(msg) + 1);

    read(sock_fd, buffer, sizeof(buffer));
    printf("Client received: %s\n", buffer);

    close(sock_fd);
    return 0;
}