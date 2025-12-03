#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

int main() {
    int fd1, fd2, fd3;
    char buffer1[100], buffer2[100];
    const char *filename = "test_file.txt";
    const char *data = "This is test data for file descriptor example.\n";
    
    printf("File Descriptor Duplication Example\n");
    printf("====================================\n\n");
    
    // Create and write to a file
    printf("1. Creating file '%s' and writing data...\n", filename);
    fd1 = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    
    if (fd1 < 0) {
        perror("open");
        exit(1);
    }
    
    write(fd1, data, strlen(data));
    printf("   File descriptor fd1 = %d\n", fd1);
    printf("   Data written: %s", data);
    
    // Duplicate file descriptor using dup()
    printf("\n2. Duplicating fd1 using dup()...\n");
    fd2 = dup(fd1);
    printf("   New file descriptor fd2 = %d\n", fd2);
    printf("   Writing additional data using fd2...\n");
    write(fd2, "Additional line written via fd2.\n", 33);
    
    // Duplicate to a specific file descriptor using dup2()
    printf("\n3. Duplicating fd1 to fd3 using dup2()...\n");
    fd3 = dup2(fd1, 10);  // Duplicate to file descriptor 10
    printf("   New file descriptor fd3 = %d\n", fd3);
    printf("   Writing additional data using fd3...\n");
    write(fd3, "Line written via fd3.\n", 22);
    
    // Close file descriptors
    printf("\n4. Closing file descriptors...\n");
    close(fd1);
    close(fd2);
    close(fd3);
    
    // Read the file to verify all writes
    printf("\n5. Reading file to verify all writes...\n");
    fd1 = open(filename, O_RDONLY);
    if (fd1 < 0) {
        perror("open for reading");
        exit(1);
    }
    
    ssize_t bytes_read = read(fd1, buffer1, sizeof(buffer1) - 1);
    buffer1[bytes_read] = '\0';
    printf("   File contents:\n%s", buffer1);
    
    close(fd1);
    
    printf("\n6. Example completed successfully!\n");
    printf("   All file descriptors (fd1, fd2, fd3) referred to the same file.\n");
    
    return 0;
}

