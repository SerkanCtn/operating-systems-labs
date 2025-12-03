# Example 03 – Process Execution with exec()

## Purpose

This example demonstrates how to use the `exec()` family of functions to replace the current process image with a new program. The child process executes a different program (in this case, the `ls` command) while the parent waits for it to complete.

## System Calls / Functions Used

- `fork()`: Creates a new child process
- `execlp()`: Replaces the current process image with a new program (searches PATH for executable)
- `wait()`: Parent waits for child to terminate
- `WIFEXITED()`: Checks if child terminated normally
- `WEXITSTATUS()`: Gets the exit status of the child

## How It Works

1. The parent process creates a child process using `fork()`.
2. In the child process, `execlp()` is called to replace the child's memory space with the `ls` program.
3. The `execlp("ls", "ls", "-l", NULL)` call:
   - Searches for "ls" in the PATH environment variable
   - Passes "ls" as the program name (argv[0])
   - Passes "-l" as the first argument (argv[1])
   - NULL indicates the end of arguments
4. After `execlp()` succeeds, the child's code is completely replaced, so any code after `execlp()` in the child will not execute.
5. The parent waits for the child to complete and then continues.

## How to Compile and Run

$ gcc main.c -o app
$ ./app

