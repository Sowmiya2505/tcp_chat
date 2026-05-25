#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;

    char buffer[1024];

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    // Configure server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind
    bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr));

    // Listen
    listen(server_fd, 5);

    printf("Server waiting for connection...\n");

    addr_size = sizeof(client_addr);

    // Accept client
    client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &addr_size);

    printf("Client connected!\n");

    while (1)
    {
        memset(buffer, 0, sizeof(buffer));

        recv(client_fd, buffer, sizeof(buffer), 0);

        printf("[Client]: %s", buffer);

        if (strncmp(buffer, "exit", 4) == 0)
        {
            printf("Client ended chat\n");
            break;
        }

        printf("[Server]: ");
        fgets(buffer, sizeof(buffer), stdin);

        send(client_fd, buffer, strlen(buffer), 0);

        if (strncmp(buffer, "exit", 4) == 0)
        {
            printf("Server ended chat\n");
            break;
        }
    }

    close(client_fd);
    close(server_fd);

    return 0;
}
