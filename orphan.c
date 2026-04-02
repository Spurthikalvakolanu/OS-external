#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main() {
    pid_t pid = fork();  // Create child process

    if (pid == 0) {
        // Child process
        printf("Child: My PID is %d\n", getpid());
        printf("Child: My parent PID before sleep: %d\n", getppid());
        sleep(10);  // Parent will exit during this time
        printf("Child: After sleep, my new parent PID: %d\n", getppid());
    }
    else if (pid > 0) {
        // Parent process
        printf("Parent: I am parent with PID %d\n", getpid());
        printf("Parent: I will exit now, child will become orphan.\n");
        _exit(0);  // Parent exits immediately → Child becomes orphan
    }
    else {
        printf("Fork failed\n");
    }

    return 0;
}
