#include<stdio.h>
#include<fcntl.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include<sys/stat.h>
#define FIFO "myfifo"

int main(){
    mkfifo(FIFO,0777);
    int fd = open(FIFO, O_RDONLY);
    if (fd == -1){
        perror(open);
        exit(1);
    }
    char buf[100];
    read(fd, buf,size0f(buf));
    printf("Reader received: %s\n", buf);
    close(fd);
    return 0;
}