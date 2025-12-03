# Example 07 – Multiple Processes and Process Tree

## Purpose

This example demonstrates creating a process tree with multiple levels. The parent creates two children, and one of the children creates its own child (grandchild), forming a hierarchical process structure.

## System Calls / Functions Used

- `fork()`: Creates new child processes
- `wait()`: Parent waits for child process to terminate
- `getpid()`: Returns the process ID of the calling process
- `getppid()`: Returns the parent process ID of the calling process
- `sleep()`: Suspends execution for a specified time

## How It Works

1. **Process Tree Structure:**
   ```
   Parent (PID: X)
   ├── Child 1 (PID: Y)
   │   └── Grandchild (PID: Z)
   └── Child 2 (PID: W)
   ```

2. **Process Creation Sequence:**
   - Parent creates Child 1
   - Parent creates Child 2
   - Child 1 creates Grandchild

3. **Process Synchronization:**
   - Grandchild completes first and exits
   - Child 1 waits for Grandchild, then exits
   - Parent waits for both Child 1 and Child 2 to complete

4. **Process IDs:**
   - Each process prints its own PID and parent's PID
   - This helps visualize the process hierarchy

This example demonstrates how processes can create complex hierarchies and how proper waiting ensures all processes complete before the parent exits.

## How to Compile and Run

$ gcc main.c -o app
$ ./app

