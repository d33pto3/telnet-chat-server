#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <string.h>     // For memset
#include <netinet/in.h> // For struct sockaddr_in
#include <unistd.h>     // For close()

#define PORT 8080
#define BACKLOG 5

int main()
{
    // socket (int domain, int type, int protocol)
    // sockfd - socket descriptor
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
    {
        perror("Socket Creation failed");
        exit(1);
    }

    // Use sockfd in bind(), listen(), accept(), etc.....

    // Reusing address/port
    // Problem: After a server closes a socket, sometimes the OS keeps the port in TIME_WAIT state.
    // This causes “Address already in use” errors when you try to bind again.
    // Solution: Use setsockopt() with SO_REUSEADDR:

    int opt = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
    {
        perror("setsockopt failed");
        exit(1);
    }
    // SOL_SOCKET → the option is at the socket API level
    // SO_REUSEADDR → allows reusing the same address/port combination

    // Define Server Address
    struct sockaddr_in address;
    memset(&address, 0, sizeof(address)); // Initialize structure with 0
    address.sin_family = AF_INET;         // IPv4
    address.sin_addr.s_addr = INADDR_ANY; // Bind to all available interfaces
    address.sin_port = htons(PORT);       // Port number (network byte order)

    // Bind the socket
    if (bind(sockfd, (struct sockaddr *)&address, sizeof(address)) < 0)
    {
        perror("Bind failed");
        close(sockfd);
        exit(1);
    }

    printf("Socket successfully bound to port %d\n", PORT);

    // Listen for incoming connections
    if (listen(sockfd, BACKLOG))
    {
        perror("Listen failed");
        close(sockfd);
        exit(1);
    }
    printf("Server listening on port %d\n", PORT);

    // Accept one client connection
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int new_socket = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);

    if (new_socket < 0)
    {
        perror("Accept failed");
        close(sockfd);
        exit(1);
    }
    printf("Client connected! Socket descriptor: %d\n", new_socket);

    // Close sockets
    close(new_socket);
    close(sockfd);

    return 0;
}