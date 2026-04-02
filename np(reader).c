#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include<fcntl.h>
#include<sys/stat.h>
#define FIFO "myfifo"

int main(){
    mkfifo(FIFO,0777);
    int fd=open(FIFO,O_RDONLY);
    char buf[20];
    read(fd, buf, sizeof(buf));
    printf("Reader received: %s\n", buf);
    close(fd);
    return 0;
}