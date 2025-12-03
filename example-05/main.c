#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <string.h>

int main() {
    int pipefd[2];
    pid_t pid;
    char buffer[100];
    const char *message = "Hello from parent process!";
    
    // Create a pipe
    if (pipe(pipefd) == -1) {
        perror("pipe");
        exit(1);
    }
    
    printf("Pipe created successfully.\n");
    printf("Pipe read end: %d, write end: %d\n", pipefd[0], pipefd[1]);
    
    // Create a child process
    pid = fork();
    
    if (pid < 0) {
        perror("fork");
        exit(1);
    } else if (pid == 0) {
        // Child process - reads from pipe
        close(pipefd[1]);  // Close write end in child
        
        printf("Child Process: Reading from pipe...\n");
        
        // Read from pipe
        ssize_t bytes_read = read(pipefd[0], buffer, sizeof(buffer) - 1);
        
        if (bytes_read < 0) {
            perror("read");
            exit(1);
        }
        
        buffer[bytes_read] = '\0';
        printf("Child Process: Received message: %s\n", buffer);
        
        close(pipefd[0]);  // Close read end
        exit(0);
    } else {
        // Parent process - writes to pipe
        close(pipefd[0]);  // Close read end in parent
        
        printf("Parent Process: Writing to pipe...\n");
        
        // Write to pipe
        if (write(pipefd[1], message, strlen(message)) < 0) {
            perror("write");
            exit(1);
        }
        
        printf("Parent Process: Message sent to child.\n");
        
        close(pipefd[1]);  // Close write end
        
        // Wait for child to complete
        wait(NULL);
        printf("Parent Process: Child has completed.\n");
    }
    
    return 0;
}

