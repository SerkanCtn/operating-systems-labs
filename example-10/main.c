#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    pid_t pid;
    
    printf("Process Groups and Sessions Example\n");
    printf("====================================\n\n");
    
    printf("Initial Process:\n");
    printf("  PID: %d\n", getpid());
    printf("  Process Group ID: %d\n", getpgrp());
    printf("  Session ID: %d\n", getsid(0));
    
    // Create a new process
    pid = fork();
    
    if (pid < 0) {
        perror("fork");
        exit(1);
    } else if (pid == 0) {
        // Child process
        printf("\nChild Process:\n");
        printf("  PID: %d\n", getpid());
        printf("  Parent PID: %d\n", getppid());
        printf("  Process Group ID: %d\n", getpgrp());
        printf("  Session ID: %d\n", getsid(0));
        
        // Create a new process group for the child
        printf("\nChild: Creating new process group...\n");
        if (setpgid(0, 0) == -1) {
            perror("setpgid");
        } else {
            printf("Child: New process group created.\n");
            printf("  New Process Group ID: %d\n", getpgrp());
        }
        
        sleep(2);
        printf("Child: Exiting...\n");
        exit(0);
    } else {
        // Parent process
        printf("\nParent Process:\n");
        printf("  PID: %d\n", getpid());
        printf("  Child PID: %d\n", pid);
        printf("  Process Group ID: %d\n", getpgrp());
        printf("  Session ID: %d\n", getsid(0));
        
        printf("\nParent: Waiting for child...\n");
        wait(NULL);
        
        printf("\nParent: Final status:\n");
        printf("  PID: %d\n", getpid());
        printf("  Process Group ID: %d\n", getpgrp());
        printf("  Session ID: %d\n", getsid(0));
    }
    
    return 0;
}

