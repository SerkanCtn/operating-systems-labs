#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>

int main() {
    pid_t pid1, pid2, pid3;
    int status;
    
    printf("Parent Process: PID = %d\n", getpid());
    printf("Creating process tree...\n\n");
    
    // Create first child
    pid1 = fork();
    
    if (pid1 < 0) {
        perror("fork");
        exit(1);
    } else if (pid1 == 0) {
        // First child process
        printf("Child 1: PID = %d, Parent PID = %d\n", getpid(), getppid());
        
        // First child creates its own child
        pid2 = fork();
        
        if (pid2 < 0) {
            perror("fork");
            exit(1);
        } else if (pid2 == 0) {
            // Grandchild process
            printf("Grandchild: PID = %d, Parent PID = %d\n", getpid(), getppid());
            sleep(1);
            printf("Grandchild: Exiting...\n");
            exit(0);
        } else {
            // First child waits for grandchild
            wait(&status);
            printf("Child 1: Grandchild has terminated.\n");
            printf("Child 1: Exiting...\n");
            exit(0);
        }
    } else {
        // Parent process
        // Create second child
        pid3 = fork();
        
        if (pid3 < 0) {
            perror("fork");
            exit(1);
        } else if (pid3 == 0) {
            // Second child process
            printf("Child 2: PID = %d, Parent PID = %d\n", getpid(), getppid());
            sleep(2);
            printf("Child 2: Exiting...\n");
            exit(0);
        } else {
            // Parent waits for both children
            printf("Parent: Waiting for children to complete...\n");
            wait(&status);  // Wait for first child
            printf("Parent: First child (PID: %d) has terminated.\n", pid1);
            
            wait(&status);  // Wait for second child
            printf("Parent: Second child (PID: %d) has terminated.\n", pid3);
            
            printf("Parent: All children have terminated. Exiting...\n");
        }
    }
    
    return 0;
}

