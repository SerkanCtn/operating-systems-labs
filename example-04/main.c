#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <sys/stat.h>

int main() {
    int fd;
    char buffer[100];
    const char *filename = "example_file.txt";
    const char *data = "Hello, Operating Systems!\nThis is a file I/O example.\n";
    
    // Create and write to a file
    printf("Creating and writing to file: %s\n", filename);
    fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    
    if (fd < 0) {
        perror("Error opening file for writing");
        exit(1);
    }
    
    // Write data to file
    if (write(fd, data, strlen(data)) < 0) {
        perror("Error writing to file");
        close(fd);
        exit(1);
    }
    
    printf("Data written successfully.\n");
    close(fd);
    
    // Read from the file
    printf("\nReading from file: %s\n", filename);
    fd = open(filename, O_RDONLY);
    
    if (fd < 0) {
        perror("Error opening file for reading");
        exit(1);
    }
    
    // Read data from file
    ssize_t bytes_read = read(fd, buffer, sizeof(buffer) - 1);
    
    if (bytes_read < 0) {
        perror("Error reading from file");
        close(fd);
        exit(1);
    }
    
    buffer[bytes_read] = '\0';  // Null-terminate the string
    printf("File contents:\n%s", buffer);
    
    close(fd);
    
    printf("\nFile operations completed successfully.\n");
    
    return 0;
}

