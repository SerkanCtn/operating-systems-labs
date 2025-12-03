# Example 04 – File Operations (Read and Write)

## Purpose

This example demonstrates basic file I/O operations using low-level system calls. It shows how to create, write to, and read from a file using `open()`, `write()`, and `read()` system calls.

## System Calls / Functions Used

- `open()`: Opens or creates a file and returns a file descriptor
- `write()`: Writes data to a file descriptor
- `read()`: Reads data from a file descriptor
- `close()`: Closes a file descriptor
- `perror()`: Prints a system error message
- `O_CREAT`: Flag to create file if it doesn't exist
- `O_WRONLY`: Flag for write-only access
- `O_RDONLY`: Flag for read-only access
- `O_TRUNC`: Flag to truncate file if it exists

## How It Works

1. **Writing to a file:**
   - `open()` is called with flags `O_CREAT | O_WRONLY | O_TRUNC` to create a new file (or truncate if exists) for writing
   - The file permissions are set to 0644 (read/write for owner, read for others)
   - `write()` writes the data string to the file
   - `close()` closes the file descriptor

2. **Reading from a file:**
   - `open()` is called with `O_RDONLY` flag to open the file for reading
   - `read()` reads data from the file into a buffer
   - The buffer is null-terminated and printed
   - `close()` closes the file descriptor

The program demonstrates both writing and reading operations on the same file.

## How to Compile and Run

$ gcc main.c -o app
$ ./app

