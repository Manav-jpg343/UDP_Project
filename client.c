
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main() {
    int client;
    struct sockaddr_in server_addr;
    char buffer[1024];
    char message[1024];

    socklen_t addr_len = sizeof(server_addr);

    // Create UDP socket
    client = socket(AF_INET, SOCK_DGRAM, 0);

    if (client < 0) {
        perror("Socket creation failed");
        return 1;
    }

    // Configure server address
    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    printf("UDP Client Started!\n");

    while (1) {
        printf("\nEnter message (type exit to quit): ");

        fgets(message, sizeof(message), stdin);
        message[strcspn(message, "\n")] = '\0';

        if (strcmp(message, "exit") == 0) {
            break;
        }

        // Send message to server
        sendto(client, message, strlen(message), 0,
               (struct sockaddr *)&server_addr,
               sizeof(server_addr));

        // Receive server response
        int n = recvfrom(client, buffer, sizeof(buffer) - 1, 0,
                         (struct sockaddr *)&server_addr,
                         &addr_len);

        if (n < 0) {
            perror("Receive failed");
            continue;
        }

        buffer[n] = '\0';

        printf("Server: %s\n", buffer);
    }

    close(client);

    printf("UDP Client Closed.\n");

    return 0;
}
