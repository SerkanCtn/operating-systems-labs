# Example 10 – Process Groups and Sessions

## Purpose

This example demonstrates process groups and sessions in Unix/Linux systems. Process groups are collections of related processes, and sessions are collections of process groups. This is important for job control and signal handling.

## System Calls / Functions Used

- `fork()`: Creates a new child process
- `getpid()`: Returns the process ID
- `getppid()`: Returns the parent process ID
- `getpgrp()`: Returns the process group ID of the calling process
- `getsid()`: Returns the session ID of the process specified by PID (0 means current process)
- `setpgid()`: Sets the process group ID for a process
- `wait()`: Parent waits for child to terminate

## How It Works

1. **Initial Process:**
   - Every process belongs to a process group
   - Process groups belong to sessions
   - Initially, parent and child are in the same process group

2. **Process Group IDs:**
   - By default, a child process inherits its parent's process group ID
   - The process group ID is typically the PID of the process group leader

3. **Creating New Process Group:**
   - `setpgid(0, 0)` creates a new process group for the current process (PID 0 means current process)
   - The process becomes the leader of its new process group
   - This is useful for job control (e.g., background processes)

4. **Sessions:**
   - A session is a collection of process groups
   - Typically, all processes started from a terminal belong to the same session
   - Sessions are used for terminal I/O and job control

5. **Use Cases:**
   - Process groups allow sending signals to all processes in a group
   - Sessions help manage terminal control and background/foreground jobs
   - Used by shells for job control (fg, bg commands)

## How to Compile and Run

$ gcc main.c -o app
$ ./app

