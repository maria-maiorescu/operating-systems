#include <stdio.h>      // printf(), perror(), fflush()
#include <stdlib.h>     // exit()
#include <unistd.h>     // dup2(), close()
#include <fcntl.h>      // open(), O_WRONLY, O_CREAT, O_TRUNC

int main() {
    int fd;

    fd = open("output.txt", O_WRONLY| O_CREAT | O_TRUNC, 0644);

    if (fd < 0) {
        printf("Error while opening the file\n");
        exit(1);
    }

    if (dup2(fd, 1) < 0) {
        printf("Error at dup2\n");
        close(fd);
        exit(1);
    }

    close(fd);

    printf("Hello! This message was redirected\n");

    fflush(stdout);

    return 0;
}