# Example 01 – Basic Process Creation with fork()

## Purpose

This example demonstrates the basic usage of the `fork()` system call to create a new process. The program shows how a single process can create a child process, and how both processes continue execution independently after the fork.

## System Calls / Functions Used

- `fork()`: Creates a new process by duplicating the calling process
- `getpid()`: Returns the process ID of the calling process
- `getppid()`: Returns the parent process ID of the calling process

## How It Works

1. The program starts as a single process and prints initial information.
2. The `fork()` system call creates a duplicate of the current process.
3. After `fork()`, execution continues in both the parent and child processes.
4. The return value of `fork()` distinguishes between parent and child:
   - In the child process, `fork()` returns 0
   - In the parent process, `fork()` returns the child's PID
   - On error, `fork()` returns -1
5. Both processes execute the code after the fork, but with different PID values.

## How to Compile and Run

$ gcc main.c -o app
$ ./app

