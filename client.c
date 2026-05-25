#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int sockfd;
    struct sockaddr_in server_addr;

    char buffer[1024];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr));

    printf("Connected to server!\n");

    while (1)
    {
        printf("[Client]: ");

        fgets(buffer, sizeof(buffer), stdin);

        send(sockfd, buffer, strlen(buffer), 0);

        if (strncmp(buffer, "exit", 4) == 0)
        {
            printf("Client exiting...\n");
            break;
        }

        memset(buffer, 0, sizeof(buffer));

        recv(sockfd, buffer, sizeof(buffer), 0);

        printf("[Server]: %s", buffer);

        if (strncmp(buffer, "exit", 4) == 0)
        {
            printf("Server ended chat\n");
            break;
        }
    }

    close(sockfd);

    return 0;
}
