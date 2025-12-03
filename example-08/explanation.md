# Example 08 – Named Pipes (FIFO) for Inter-Process Communication

## Purpose

This example demonstrates inter-process communication using named pipes (FIFOs). Unlike unnamed pipes, named pipes exist as files in the filesystem and can be used by unrelated processes.

## System Calls / Functions Used

- `mkfifo()`: Creates a named pipe (FIFO) file
- `open()`: Opens the FIFO for reading or writing
- `write()`: Writes data to the FIFO
- `read()`: Reads data from the FIFO
- `close()`: Closes the file descriptor
- `unlink()`: Removes the FIFO file from filesystem
- `fork()`: Creates a child process
- `wait()`: Parent waits for child
- `O_WRONLY`: Flag for write-only access
- `O_RDONLY`: Flag for read-only access

## How It Works

1. **FIFO Creation:**
   - `mkfifo(FIFO_NAME, 0666)` creates a named pipe file with read/write permissions
   - The FIFO appears as a file in the filesystem but behaves like a pipe

2. **Process Creation:**
   - Parent creates a child process
   - Child acts as writer, parent acts as reader

3. **Communication:**
   - **Writer (Child):** Opens FIFO with `O_WRONLY` and writes data
   - **Reader (Parent):** Opens FIFO with `O_RDONLY` and reads data
   - Opening a FIFO blocks until both ends are opened (reader and writer)

4. **Cleanup:**
   - Both processes close their file descriptors
   - `unlink()` removes the FIFO file from the filesystem

Named pipes are useful for communication between unrelated processes and persist until explicitly removed.

## How to Compile and Run

$ gcc main.c -o app
$ ./app

