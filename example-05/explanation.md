# Example 05 – Inter-Process Communication with Pipes

## Purpose

This example demonstrates inter-process communication (IPC) using unnamed pipes. A pipe allows data to flow from one process to another. The parent process writes data to the pipe, and the child process reads it.

## System Calls / Functions Used

- `pipe()`: Creates a pipe and returns two file descriptors (read end and write end)
- `fork()`: Creates a child process
- `write()`: Writes data to a file descriptor (pipe write end)
- `read()`: Reads data from a file descriptor (pipe read end)
- `close()`: Closes a file descriptor
- `wait()`: Parent waits for child to complete

## How It Works

1. **Pipe Creation:**
   - `pipe(pipefd)` creates a pipe and stores file descriptors in `pipefd[0]` (read end) and `pipefd[1]` (write end)

2. **Process Creation:**
   - `fork()` creates a child process
   - Both parent and child have access to the pipe file descriptors

3. **Communication:**
   - **Parent process:** Closes the read end (`pipefd[0]`) and writes data to the write end (`pipefd[1]`)
   - **Child process:** Closes the write end (`pipefd[1]`) and reads data from the read end (`pipefd[0]`)

4. **Cleanup:**
   - Each process closes its unused end of the pipe
   - Parent waits for child to complete

Pipes are unidirectional - data flows from the write end to the read end. Closing unused ends is important for proper pipe behavior.

## How to Compile and Run

$ gcc main.c -o app
$ ./app

