# Example 06 – Signal Handling

## Purpose

This example demonstrates how to handle signals in a C program. Signals are software interrupts sent to a process to notify it of events. The program shows how to register signal handlers and how processes can send signals to each other.

## System Calls / Functions Used

- `signal()`: Registers a signal handler function for a specific signal
- `kill()`: Sends a signal to a process (or process group)
- `fork()`: Creates a child process
- `waitpid()`: Waits for a specific child process to change state
- `WNOHANG`: Flag to return immediately if no child has exited
- `SIGINT`: Interrupt signal (typically sent by Ctrl+C)
- `SIGUSR1`: User-defined signal 1

## How It Works

1. **Signal Handler Registration:**
   - `signal(SIGINT, signal_handler)` registers a custom handler for SIGINT (Ctrl+C)
   - `signal(SIGUSR1, signal_handler)` registers a handler for SIGUSR1

2. **Process Creation:**
   - A child process is created using `fork()`

3. **Signal Sending:**
   - The child process sends SIGUSR1 to the parent using `kill(getppid(), SIGUSR1)`
   - The parent's signal handler catches and processes the signal

4. **Signal Handling:**
   - When a signal is received, the registered handler function is called
   - The handler can perform custom actions instead of the default behavior
   - After handling, the process continues execution

5. **Default vs Custom Behavior:**
   - Without a handler, SIGINT would terminate the process
   - With a custom handler, the process can continue or perform cleanup

## How to Compile and Run

$ gcc main.c -o app
$ ./app

