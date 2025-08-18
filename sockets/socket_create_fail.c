#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>

int main()
{
    // socket (int domain, int type, int protocol)
    int sockfd = socket(-1, SOCK_STREAM, 0); // invalid domain

    if (sockfd < 0)
    {
        perror("Socket Creation Failed");
        exit(1);
    }

    return 0;
}