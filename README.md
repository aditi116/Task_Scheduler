# Task Scheduler

A simple command-line task scheduler program written in C.

## Features

- Add tasks with priority levels (1-10)
- Remove tasks by ID
- View all tasks in priority order
- Mark tasks as done
- Execute all tasks sequentially
- Display next task to execute
- Dynamic memory management

## Compilation

Compile with GCC:

```bash
gcc task.c -o task.exe
```

## Usage

Run the executable:

```bash
./task.exe
```

Select an option from the menu:
1. **Add Task** - Create a new task with ID, description, and priority
2. **Remove Task** - Delete a task by its ID
3. **Show Next Task** - View the highest priority task
4. **View All Tasks** - List all tasks in order
5. **Execute All Tasks** - Process all tasks and remove them
6. **Mark Task as Done** - Complete and remove a task
7. **Exit** - Close the program

## Data Structure

Uses a linked list-based priority queue where tasks are sorted by priority (lower numbers = higher priority).

## Author

Created for basic task management demonstration.
