#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<sys/stat.h>
#include<string.h>
#include<fcntl.h>
#define FIFO "myfifo"

int main(){
    mkfifo(FIFO,0777);
    int fd=open(FIFO,O_WRONLY);
    char msg[20] = "Hello from writer!";
    write(fd, msg, strlen(msg)+1);
    close(fd);
    return 0;
    
}

//gcc filename.c -o somename and./a.out to compile and run the code