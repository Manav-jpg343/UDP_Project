
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main() {
    int server;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];
    socklen_t addr_len = sizeof(client_addr);

    // Create UDP socket
    server = socket(AF_INET, SOCK_DGRAM, 0);

    if (server < 0) {
        perror("Socket creation failed");
        return 1;
    }

    // Configure server address
    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    if (bind(server, (struct sockaddr *)&server_addr,
             sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server);
        return 1;
    }

    printf("UDP Server is running on port 8080...\n");

    while (1) {
        memset(buffer, 0, sizeof(buffer));

        int n = recvfrom(server, buffer, sizeof(buffer) - 1, 0,
                         (struct sockaddr *)&client_addr,
                         &addr_len);

        if (n < 0) {
            perror("Receive failed");
            continue;
        }

        buffer[n] = '\0';

        printf("Client: %s\n", buffer);

        // Send response to client
        char response[] = "Message received by UDP Server";

        sendto(server, response, strlen(response), 0,
               (struct sockaddr *)&client_addr, addr_len);

        printf("Response sent to client.\n");
    }

    close(server);
    return 0;
}
