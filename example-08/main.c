#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <sys/wait.h>
#include <errno.h>

#define FIFO_NAME "myfifo"

int main() {
    pid_t pid;
    int fd;
    char buffer[100];
    const char *message = "Hello from writer process!";
    
    // Create a named pipe (FIFO)
    if (mkfifo(FIFO_NAME, 0666) == -1) {
        perror("mkfifo");
        // If FIFO already exists, that's okay
        if (errno != EEXIST) {
            exit(1);
        }
    }
    
    printf("Named pipe (FIFO) '%s' created.\n", FIFO_NAME);
    
    // Create a child process
    pid = fork();
    
    if (pid < 0) {
        perror("fork");
        exit(1);
    } else if (pid == 0) {
        // Child process - Writer
        printf("Writer Process: Opening FIFO for writing...\n");
        fd = open(FIFO_NAME, O_WRONLY);
        
        if (fd < 0) {
            perror("open for writing");
            exit(1);
        }
        
        printf("Writer: Writing message to FIFO...\n");
        if (write(fd, message, strlen(message)) < 0) {
            perror("write");
            exit(1);
        }
        
        printf("Writer: Message written: %s\n", message);
        close(fd);
        exit(0);
    } else {
        // Parent process - Reader
        printf("Reader Process: Opening FIFO for reading...\n");
        fd = open(FIFO_NAME, O_RDONLY);
        
        if (fd < 0) {
            perror("open for reading");
            exit(1);
        }
        
        printf("Reader: Reading from FIFO...\n");
        ssize_t bytes_read = read(fd, buffer, sizeof(buffer) - 1);
        
        if (bytes_read < 0) {
            perror("read");
            exit(1);
        }
        
        buffer[bytes_read] = '\0';
        printf("Reader: Received message: %s\n", buffer);
        
        close(fd);
        
        // Wait for child
        wait(NULL);
        
        // Remove the FIFO
        unlink(FIFO_NAME);
        printf("Reader: FIFO removed.\n");
    }
    
    return 0;
}

