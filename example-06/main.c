#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>

// Signal handler function
void signal_handler(int sig) {
    if (sig == SIGINT) {
        printf("\nReceived SIGINT (Ctrl+C). Signal handler executed!\n");
        printf("Process will continue execution...\n");
    } else if (sig == SIGUSR1) {
        printf("Received SIGUSR1 signal. Custom signal handler executed!\n");
    }
}

int main() {
    pid_t pid;
    
    printf("Signal Handling Example\n");
    printf("Process PID: %d\n", getpid());
    
    // Register signal handlers
    signal(SIGINT, signal_handler);
    signal(SIGUSR1, signal_handler);
    
    printf("\nSignal handlers registered:\n");
    printf("- SIGINT (Ctrl+C) will be caught\n");
    printf("- SIGUSR1 will be caught\n");
    
    // Create a child process
    pid = fork();
    
    if (pid < 0) {
        perror("fork");
        exit(1);
    } else if (pid == 0) {
        // Child process
        printf("\nChild Process: PID = %d\n", getpid());
        printf("Child: Sleeping for 5 seconds...\n");
        sleep(5);
        
        printf("Child: Sending SIGUSR1 to parent (PID: %d)...\n", getppid());
        kill(getppid(), SIGUSR1);
        
        printf("Child: Exiting...\n");
        exit(0);
    } else {
        // Parent process
        printf("\nParent Process: PID = %d\n", getpid());
        printf("Parent: Waiting for signals...\n");
        printf("Try pressing Ctrl+C or wait for child to send SIGUSR1\n");
        
        // Wait for child and handle signals
        while (1) {
            sleep(1);
            // Check if child has terminated
            if (waitpid(pid, NULL, WNOHANG) == pid) {
                printf("Parent: Child has terminated.\n");
                break;
            }
        }
        
        printf("Parent: Exiting...\n");
    }
    
    return 0;
}

