# Example 02 – Process Synchronization with fork() and wait()

## Purpose

This example demonstrates how a parent process can wait for its child process to complete using the `wait()` system call. This ensures proper synchronization between parent and child processes and prevents zombie processes.

## System Calls / Functions Used

- `fork()`: Creates a new child process
- `wait()`: Suspends the calling process until one of its children terminates
- `WIFEXITED()`: Checks if the child terminated normally
- `WEXITSTATUS()`: Extracts the exit status of the child
- `exit()`: Terminates the calling process with a status value
- `sleep()`: Suspends execution for a specified number of seconds

## How It Works

1. The parent process creates a child process using `fork()`.
2. The child process performs some work (simulated with `sleep(2)`) and then exits.
3. The parent process calls `wait()` to block until the child process terminates.
4. Once the child exits, `wait()` returns and the parent can check the child's exit status.
5. The parent then continues its execution after the child has completed.

This pattern prevents zombie processes (defunct processes) that occur when a child terminates but the parent doesn't wait for it.

## How to Compile and Run

$ gcc main.c -o app
$ ./app

