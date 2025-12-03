#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>

int main() {
    pid_t pid;
    int status;
    
    printf("Parent Process: PID = %d\n", getpid());
    
    // Create a child process
    pid = fork();
    
    if (pid < 0) {
        fprintf(stderr, "Fork failed\n");
        exit(1);
    } else if (pid == 0) {
        // Child process
        printf("Child Process: PID = %d, Parent PID = %d\n", getpid(), getppid());
        printf("Child: Starting work...\n");
        
        // Simulate some work
        sleep(2);
        
        printf("Child: Work completed. Exiting...\n");
        exit(0);  // Child exits with status 0
    } else {
        // Parent process
        printf("Parent: Created child with PID = %d\n", pid);
        printf("Parent: Waiting for child to complete...\n");
        
        // Wait for child process to terminate
        wait(&status);
        
        if (WIFEXITED(status)) {
            printf("Parent: Child exited with status %d\n", WEXITSTATUS(status));
        }
        
        printf("Parent: Child process has terminated. Parent continuing...\n");
    }
    
    return 0;
}

