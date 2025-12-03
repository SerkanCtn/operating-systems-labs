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
        // Child process - replace itself with a new program
        printf("Child Process: PID = %d\n", getpid());
        printf("Child: About to execute 'ls -l' command...\n");
        
        // Execute the ls command
        execlp("ls", "ls", "-l", NULL);
        
        // This line should never be reached if execlp succeeds
        fprintf(stderr, "execlp failed\n");
        exit(1);
    } else {
        // Parent process
        printf("Parent: Created child with PID = %d\n", pid);
        printf("Parent: Waiting for child to complete...\n");
        
        // Wait for child to finish
        wait(&status);
        
        if (WIFEXITED(status)) {
            printf("Parent: Child process completed with status %d\n", WEXITSTATUS(status));
        }
        
        printf("Parent: Continuing execution...\n");
    }
    
    return 0;
}

