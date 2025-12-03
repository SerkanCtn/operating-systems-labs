# Example 09 – File Descriptor Duplication

## Purpose

This example demonstrates how to duplicate file descriptors using `dup()` and `dup2()` system calls. Multiple file descriptors can refer to the same file, and writes through any of them affect the same file position.

## System Calls / Functions Used

- `open()`: Opens a file and returns a file descriptor
- `dup()`: Duplicates a file descriptor, returns the lowest available descriptor
- `dup2()`: Duplicates a file descriptor to a specific descriptor number
- `write()`: Writes data to a file descriptor
- `read()`: Reads data from a file descriptor
- `close()`: Closes a file descriptor

## How It Works

1. **File Creation:**
   - A file is created and opened, returning file descriptor `fd1`
   - Data is written using `fd1`

2. **Descriptor Duplication with dup():**
   - `dup(fd1)` creates a duplicate of `fd1` and returns the lowest available file descriptor (typically `fd1 + 1`)
   - Both `fd1` and `fd2` now refer to the same file
   - Writing through `fd2` continues from the current file position

3. **Descriptor Duplication with dup2():**
   - `dup2(fd1, 10)` duplicates `fd1` to a specific descriptor number (10)
   - If descriptor 10 was already open, it's closed first
   - `fd1` and `fd3` (which is 10) both refer to the same file

4. **Shared File Position:**
   - All duplicated descriptors share the same file offset
   - Writes through any descriptor advance the file position for all descriptors

5. **Cleanup:**
   - All descriptors must be closed independently
   - The file is then read to verify all writes were successful

This is useful for redirecting standard input/output/error or sharing file access between processes.

## How to Compile and Run

$ gcc main.c -o app
$ ./app

