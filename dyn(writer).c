// writer.c - Named Pipe Writer (takes input from user and sends once)

#include <stdio.h>      // printf, fgets
#include <stdlib.h>     // exit
#include <fcntl.h>      // open
#include <sys/stat.h>   // mkfifo
#include <unistd.h>     // write, close
#include <string.h>     // strlen

#define FIFO "myfifo"   // Name of the FIFO file

int main() {
    // Create the FIFO (if it already exists, this will just fail silently in most labs)
    mkfifo(FIFO, 0777);

    // Open FIFO for writing
    int fd = open(FIFO, O_WRONLY);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    char msg[100];

    printf("Enter a message: ");
    // Take one line of input from user
    fgets(msg, sizeof(msg), stdin);

    // Write the entered message into FIFO (including '\0')
    write(fd, msg, strlen(msg) + 1);

    // Close FIFO
    close(fd);

    return 0;
}
