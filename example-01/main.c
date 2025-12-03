#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main() {
    pid_t pid;
    
    printf("Before fork()\n");
    printf("Process ID: %d\n", getpid());
    printf("Parent Process ID: %d\n", getppid());
    
    // Create a new process
    pid = fork();
    
    if (pid < 0) {
        // Error occurred
        fprintf(stderr, "Fork failed\n");
        return 1;
    } else if (pid == 0) {
        // Child process
        printf("\n--- Child Process ---\n");
        printf("Process ID: %d\n", getpid());
        printf("Parent Process ID: %d\n", getppid());
        printf("Child: Hello from child process!\n");
    } else {
        // Parent process
        printf("\n--- Parent Process ---\n");
        printf("Process ID: %d\n", getpid());
        printf("Child Process ID: %d\n", pid);
        printf("Parent: Hello from parent process!\n");
    }
    
    printf("After fork() - This line is printed by both processes\n");
    
    return 0;
}

