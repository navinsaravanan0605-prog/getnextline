*This project has been created as part of the 42 curriculum by nsaravan.*

# get_next_line

## Description

`get_next_line` is a 42 project where the goal is to create a function that reads and returns one line at a time from a file descriptor.

The function prototype is:

```c
char	*get_next_line(int fd);
```

Each time `get_next_line()` is called, it returns the next available line from the given file descriptor. The returned line includes the terminating newline character `\n` when one exists. If the end of the file is reached and the final line does not end with `\n`, the function returns that final line without a newline. When there is nothing left to read, or if an error occurs, the function returns `NULL`.

This project introduces an important C concept: static variables. A static variable is used to remember leftover data between function calls.

## Instructions

The mandatory files are:

```text
get_next_line.c
get_next_line_utils.c
get_next_line.h
```

To compile with a specific buffer size:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o test
```

To compile without defining `BUFFER_SIZE` manually:

```bash
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c -o test
```

A default `BUFFER_SIZE` is defined in the header file if it is not provided during compilation.

Example usage:

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("test.txt", O_RDONLY);
	if (fd < 0)
		return (1);
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

Example file:

```text
Hello
World
42
```

Expected output:

```text
Hello
World
42
```

## Algorithm and Design Choices

The main challenge of this project is that `read()` does not necessarily return exactly one line. It reads a fixed number of bytes based on `BUFFER_SIZE`. Because of this, a single call to `read()` may return only part of a line, one full line, or even multiple lines at once.

To solve this, the implementation uses a static variable called `stash`. The stash stores data that has already been read but has not yet been returned as a complete line.

The algorithm works as follows:

1. Check whether the file descriptor and `BUFFER_SIZE` are valid.
2. Read from the file descriptor into a buffer.
3. Join the buffer content into the stash.
4. Continue reading until the stash contains a newline character or until `read()` reaches the end of the file.
5. Extract one complete line from the stash.
6. Save the remaining data after the extracted line back into the stash.
7. Return the extracted line.

This makes it possible to call `get_next_line()` repeatedly and receive one line at a time.

## Static Variable Explanation

A normal local variable disappears when a function ends. A static variable keeps its value between function calls.

In this project, the static variable is needed because the function may read more data than it returns.

Example:

```text
File content: Hello\nWorld\n
```

If `read()` reads:

```text
Hello\nWorld\n
```

`get_next_line()` should only return:

```text
Hello\n
```

The remaining text:

```text
World\n
```

must be saved for the next call. This saved leftover data is stored in the static stash.

## Helper Functions

Since the project does not allow the use of libft, the required string helper functions are recreated inside `get_next_line_utils.c`.

The helper functions include:

| Function | Purpose |
|---------|---------|
| `ft_strlen` | Counts the length of a string |
| `ft_strchr` | Searches for a character, especially `\n` |
| `ft_strdup` | Duplicates a string using allocated memory |
| `ft_strjoin_free` | Joins two strings and frees the old stash |

These helpers are used to manage strings safely while reading and storing data.

## Buffer Size

`BUFFER_SIZE` controls how many bytes are read at a time.

Examples:

```bash
-D BUFFER_SIZE=1
-D BUFFER_SIZE=42
-D BUFFER_SIZE=9999
```

The function must work correctly with different buffer sizes. A small buffer size means the function reads very little at a time, while a large buffer size means it may read more than one line at once. The stash system is what allows the function to handle both cases correctly.

## Error Handling

The function returns `NULL` when:

- the file descriptor is invalid
- `BUFFER_SIZE` is less than or equal to zero
- `read()` returns an error
- there is nothing left to read
- memory allocation fails

Allocated memory is freed when it is no longer needed to avoid memory leaks.

## Resources

The following resources were used to understand and test the project:

- 42 get_next_line subject
- C manual page for `read`
- C manual page for `malloc`
- C manual page for `free`
- C manual page for `open`
- C manual page for file descriptors
- Peer discussion and review
- Manual tests with different files and buffer sizes
- Valgrind for memory leak checking

## AI Usage

AI was used as a learning assistant to better understand the concepts behind the project, especially:

- file descriptors
- the `read()` function
- `BUFFER_SIZE`
- static variables
- stash/leftover management
- memory allocation and freeing
- testing strategy
- debugging compile errors and edge cases

AI was used for explanation and learning support. The implementation was tested manually with different file types, different `BUFFER_SIZE` values, standard input, Norminette, and Valgrind.

## Testing

The project was tested with:

```text
BUFFER_SIZE=1
BUFFER_SIZE=42
BUFFER_SIZE=9999
```

The following cases were tested:

- normal multi-line file
- empty file
- file containing only one newline
- file containing multiple newlines
- long line
- file without a final newline
- standard input
- Valgrind memory leak checks

The final tests showed no memory leaks and no Valgrind errors.

## Notes

This implementation is for the mandatory part only.

The bonus part, which requires handling multiple file descriptors at the same time using bonus files, was not implemented because it is outside the mandatory requirements.
