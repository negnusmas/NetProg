#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFSIZE 256

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <host>\n", argv[0]);
        return 1;
    }

    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    /* Таймаут 3 секунды на приём */
    struct timeval tv;
    tv.tv_sec = 3;
    tv.tv_usec = 0;
    if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) < 0) {
        perror("setsockopt");
        close(sockfd);
        return 1;
    }

    struct sockaddr_in server;
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(13);
    if (inet_pton(AF_INET, argv[1], &server.sin_addr) <= 0) {
        perror("inet_pton");
        close(sockfd);
        return 1;
    }

    /* Отправляем пустой (0 байт) UDP-пакет для запуска ответа daytime */
    if (sendto(sockfd, NULL, 0, 0,
               (struct sockaddr*)&server, sizeof(server)) < 0) {
        perror("sendto");
        close(sockfd);
        return 1;
    }

    char buf[BUFSIZE];
    struct sockaddr_in from;
    socklen_t fromlen = sizeof(from);

    ssize_t n = recvfrom(sockfd, buf, BUFSIZE - 1, 0,
                         (struct sockaddr*)&from, &fromlen);
    if (n < 0) {
        if (errno == EAGAIN || errno == EWOULDBLOCK) {
            fprintf(stderr, "Timeout: no response from %s within 3s\n", argv[1]);
        } else {
            perror("recvfrom");
        }
        close(sockfd);
        return 1;
    }

    buf[n] = '\0';
    printf("%s", buf);
    if (n == 0 || buf[n-1] != '\n')
        printf("\n");

    close(sockfd);
    return 0;
}
