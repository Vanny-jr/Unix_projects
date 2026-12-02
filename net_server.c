#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr;
    char buffer[100];

    // create Internet socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    // Set up IP and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind and Listen
    bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(server_fd, 5);
    printf("Network server listening on port 880...\n");

    // Accept connection
    client_fd = accept(server_fd, NULL, NULL);

    // Two-way communication
    read(client_fd, buffer, sizeof(buffer));
    printf("Server received over network: %s\n", buffer);

    
    char *reply = "Loud and clear over this TCP port 8080";
    write(client_fd, reply, strlen(reply) + 1);

    close(client_fd);
    close(server_fd);
    return 0;
}

