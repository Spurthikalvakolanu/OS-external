#include<stdio.h>
#include<unistd.h>

int main(){
    int fd[2];
    pipe(fd);
    
    if (fork()==0){
        char msg[20];
        read(fd[0],msg,sizeof(msg));
        printf("Child received from parents:%s\n",msg);
    }
    else{
        write(fd[1],"hello",6);
        
    }
    return 0;
}
