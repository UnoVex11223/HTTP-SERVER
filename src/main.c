#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

#define PORT "8080"
#define BACKLOG 10

int main(void)
{
    int status;
    struct addrinfo hints;
    struct addrinfo *servinfo;

    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    /* 1. Work out the address and port to listen on */
    if ((status = getaddrinfo(NULL, PORT, &hints, &servinfo)) != 0) {
        fprintf(stderr, "gai error: %s\n", gai_strerror(status));
        exit(1);
    }

    /* 2. Create the socket */
    int sockfd = socket(servinfo->ai_family, servinfo->ai_socktype, servinfo->ai_protocol);
    if (sockfd == -1) {
        perror("socket");
        freeaddrinfo(servinfo);
        exit(1);
    }

    /* 3. Allow reusing the port right after a restart */
    int yes = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes) == -1) {
        perror("setsockopt");
        close(sockfd);
        freeaddrinfo(servinfo);
        exit(1);
    }

    /* 4. Claim the address and port */
    if (bind(sockfd, servinfo->ai_addr, servinfo->ai_addrlen) == -1) {
        perror("bind");
        close(sockfd);
        freeaddrinfo(servinfo);
        exit(1);
    }

    freeaddrinfo(servinfo);

    /* 5. Start accepting connections */
    if (listen(sockfd, BACKLOG) == -1) {
        perror("listen");
        close(sockfd);
        exit(1);
    }

    printf("Listening on port %s (socket fd %d)\n", PORT, sockfd);

    close(sockfd);
    return 0;
}
