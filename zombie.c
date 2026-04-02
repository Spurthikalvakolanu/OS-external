#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    pid_t pid = fork();   // Create child process

    if (pid == 0) {
        // Child process
        printf("Child: This is child process with PID: %d\n", getpid());
        _exit(0);  // Child exits immediately (becomes zombie until parent waits)
    }
    else if (pid > 0) {
        // Parent process
        printf("Parent: This is parent process. The child PID is %d\n", pid);
        printf("Parent: Sleeping so child becomes a zombie...\n");
        sleep(10);   // During this time, child is zombie

        printf("Parent: Now parent is removing the zombie child process.\n");
        wait(NULL);  // Reaps the child
    }
    else {
        // fork() failed
        printf("Fork failed\n");
    }

    return 0;
}
