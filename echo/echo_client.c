#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFSIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <host>\n", argv[0]);
        return 1;
    }

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) { perror("socket"); return 1; }

    struct sockaddr_in server;
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(7);
    if (inet_pton(AF_INET, argv[1], &server.sin_addr) <= 0) {
        perror("inet_pton"); close(sockfd); return 1;
    }

    if (connect(sockfd, (struct sockaddr*)&server, sizeof(server)) < 0) {
        perror("connect"); close(sockfd); return 1;
    }

    char sendbuf[BUFSIZE];
    printf("Enter message: ");
    fflush(stdout);
    if (fgets(sendbuf, BUFSIZE, stdin) == NULL) {
        close(sockfd); return 0;
    }

    send(sockfd, sendbuf, strlen(sendbuf), 0);

    char recvbuf[BUFSIZE];
    ssize_t n = recv(sockfd, recvbuf, BUFSIZE - 1, 0);
    if (n > 0) {
        recvbuf[n] = '\0';
        printf("Echo: %s", recvbuf);
    }

    close(sockfd);
    return 0;
}
