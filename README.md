*This project has been created as part of the 42 curriculum by helaouta.*

## Description
The **get_next_line** project consists of implementing a C function that reads and returns a single line from a file descriptor each time it is called.

The goal of this project is to handle buffered input correctly using the `read()` system call, while supporting lines of arbitrary length and managing memory safely. The function must preserve unread data between calls so that lines split across multiple reads are reconstructed properly.

As a bonus, this implementation extends the same logic to support **multiple file descriptors simultaneously** by maintaining a separate persistent stash for each descriptor.


## Instructions

### Compilation
The project must be compiled with a C compiler and requires `BUFFER_SIZE` to be defined at compile time.

Example:
```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=4 main.c get_next_line.c get_next_line_utils.c
```


## Usage

Call get_next_line(int fd) repeatedly with a valid file descriptor to read lines sequentially.
Each call returns:
A newly allocated string containing the next line (including '\n' if present)
NULL when the end of file is reached or an error occurs

## Resources

### References
- `man 2 read` — POSIX read system call
- `man 3 malloc`, `man 3 free` — dynamic memory management
- `man 3 strchr`, `man 3 memmove` — reference behavior for string and memory functions
- 42 documentation: *get_next_line* project subject

### AI Usage
AI was used mostly in voice mode for clarification of concepts.

## Algorithm

This implementation of `get_next_line` is based on a **persistent stash approach**, where unread data is stored between function calls to allow correct line-by-line reading.

### Overview
- A static stash is used to keep leftover data that has been read from the file descriptor but not yet returned.
- Data is read in fixed-size chunks (`BUFFER_SIZE`) and appended to the stash until a newline character is found or end-of-file is reached.
- Once enough data is available, the next line is extracted from the stash and returned.

### Steps
1. **Reading**
   - A temporary buffer is allocated and filled using `read()`.
   - The buffer is appended to the stash until a newline is present or no more data can be read.

2. **Line Extraction**
   - If a newline exists, characters up to and including the newline are copied into a newly allocated string.
   - If no newline exists, the remaining contents of the stash are returned as the final line.

3. **Stash Update**
   - After extracting a line, any remaining data after the newline is preserved in the stash for the next call.
   - If no data remains, the stash is freed.

### Bonus Handling
For the bonus part, a separate stash is maintained for each file descriptor, allowing multiple descriptors to be read independently without losing state.

### Justification
This algorithm ensures:
- Correct handling of lines of arbitrary length
- Minimal and controlled use of `read()` calls
- Safe memory management with no data loss between calls
- Compliance with the project requirement to preserve state across function invocations

The stash-based design provides a clear and reliable solution that balances simplicity, correctness, and maintainability.
