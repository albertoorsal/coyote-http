/**
 * Project: CoyoteHTTP Server
 * Author: Alberto Ornelas
 * Date Started: 13 July 2026
 */
#include <stdio.h>
#include <stdlib.h>
#include "server.h"

#define DEFAULT_PORT 8080


int main(int argc, char **argv){
    int port = DEFAULT_PORT;

    if (argc > 1){
        port = atoi(argv[1]);
        if (port <= 0 || port > 65535) {
            fprintf(stderr, "usage: %s [port]  (port must be 1-65535)\n", argv[0]);
            return 1;
        }
    }

    int fd = create_server_socket(port);
    if (fd == -1) return 1;

    run_server(fd, port);
}