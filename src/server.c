#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>      /* read, write, close */
#include <arpa/inet.h>   /* socket, htons, sockaddr_in, INADDR_ANY */

#include "server.h"

int create_server_socket(int port) {
    /* 1. socket() - create the endpoint. IPv4, SOCK_STREAM = TCP. */
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket");
        return -1;
    }

    /* Allow inmediate reuse of the port after the server exists, so a quicl
    * restart doesn't fail with "Address already in use." */
    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1) {
        perror("setsockopt");
        close(server_fd);
        return -1;
    }

    /* 2. bind() - attach the socket to an address  + port */
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr)); // zero the whole struct first
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;       /* any local interface */
    addr.sin_port = htons((uint16_t)port);

    if (bind(server_fd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        close(server_fd);
        return -1;
    }

    /* 3. listen() - mark socket as passive; queue up to 10 pending connections */
    if (listen(server_fd, 10) == -1) {
        perror("listen");
        close(server_fd);
        return -1;
    }

    return server_fd;
}

void run_server(int server_fd, int port) {
    printf("Listening on port %d...\n", port);
    fflush(stdout);

    /* 4. accept() - block until a client connects; get a new fd for it.
        server_fd is the front door; client_fd is the conversation */
    int client_fd;
    while (1){
        client_fd = accept(server_fd, NULL, NULL);
        if (client_fd == -1) {
            perror("accept");
            //close(server_fd);
            continue;
        }

        /* 5. read() - pull the bytes the client into buffer. */
        char buffer[4096];
        ssize_t n = read(client_fd, buffer, sizeof(buffer) - 1);
        if (n == -1){
            perror("read");
            close(client_fd);
            continue;
        }

        buffer[n] = '\0'; // null terminate so we can print as a string.
        printf("---- received %zd bytes ----\n%s\n----------------------------\n", n, buffer);
        fflush(stdout);


        // Hardcoded hello world
        const char *response =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html\r\n"
            "Content-Length: 13\r\n"
            "\r\n"
            "Hello, world!";
        write(client_fd, response, strlen(response));

        close(client_fd);
    }

    close(server_fd);
}
