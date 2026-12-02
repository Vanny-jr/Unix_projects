#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>

int main() {
    int server_fd, client_fd;
    struct sockaddr_un server_addr;
    char buffer[100];

    // Create unnamed Unix stream socket
    server_fd = socket(AF_UNIX, SOCK_STREAM, 0);

    // Prepare sockets name
    server_addr.sun_family = AF_UNIX;
    strcpy(server_addr.sun_path, "my_socket");

    // Bind name to the socket
    bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen
    listen(server_fd, 5);
    printf("Server waiting for client on 'my_socket'...\n");

    // Accept client
    client_fd = accept(server_fd, NULL, NULL);
    printf("Client connected\n");

    // Two-way chat
    int bytes = read(client_fd, buffer, sizeof(buffer) - 1);
    buffer[bytes] = '\0';
    printf("Server received: %s\n", buffer);

    char *reply = "Hello back from the Server!";
    write(client_fd, reply, strlen(reply) + 1);


    // clean up
    close(client_fd);
    close(server_fd);
    unlink("my_socket");
    return 0;
}
