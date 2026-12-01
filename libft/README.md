*This project has been created as part of the 42 curriculum by fgirault.*

# Libft

## Description

**Libft** is my first C library, built as part of the 42 curriculum. The goal is to understand how common standard functions work by reimplementing them from scratch, and to build a personal toolbox that can be reused in every later C project of the cursus.

The library is compiled into a static archive, `libft.a`, and is split into three parts, as required by the subject:

1. **Libc functions**: re-implementations of standard functions, with the same prototypes and behaviors as the originals, prefixed with `ft_`.
2. **Additional functions**: useful functions that are either not in the libc or exist in a different form (string manipulation, number conversion, file descriptor output).
3. **Linked list functions**: a small API to manipulate singly linked lists built on the `t_list` structure.

### Library overview

**Part 1: Libc functions**

| Category | Functions |
|---|---|
| Character checks | `ft_isalpha`, `ft_isdigit`, `ft_isalnum`, `ft_isascii`, `ft_isprint` (return `1` on match, `0` otherwise) |
| Character conversion | `ft_toupper`, `ft_tolower` |
| Memory | `ft_memset`, `ft_bzero`, `ft_memcpy`, `ft_memmove`, `ft_memchr`, `ft_memcmp`, `ft_calloc` |
| Strings | `ft_strlen`, `ft_strlcpy`, `ft_strlcat`, `ft_strchr`, `ft_strrchr`, `ft_strncmp`, `ft_strnstr`, `ft_strdup` |
| Conversion | `ft_atoi` |

**Part 2: Additional functions**

| Function | Description |
|---|---|
| `ft_substr` | Allocates and returns a substring of `s`, starting at `start`, of maximum length `len`. |
| `ft_strjoin` | Allocates and returns the concatenation of `s1` and `s2`. |
| `ft_strtrim` | Allocates and returns a copy of `s1` without the characters of `set` at its beginning and end. |
| `ft_split` | Allocates and returns a `NULL`-terminated array of strings obtained by splitting `s` on the delimiter `c`. |
| `ft_itoa` | Allocates and returns the string representation of an integer (negative numbers and `INT_MIN` handled). |
| `ft_strmapi` | Applies `f(index, char)` to each character and returns a new string of the results. |
| `ft_striteri` | Applies `f(index, &char)` to each character of a string, in place. |
| `ft_putchar_fd` | Writes a character to a file descriptor. |
| `ft_putstr_fd` | Writes a string to a file descriptor. |
| `ft_putendl_fd` | Writes a string followed by a newline to a file descriptor. |
| `ft_putnbr_fd` | Writes an integer to a file descriptor. |

**Part 3: Linked lists**

The following structure is declared in `libft.h`:

```c
typedef struct s_list
{
	void			*content;
	struct s_list	*next;
}					t_list;
```

| Function | Description |
|---|---|
| `ft_lstnew` | Creates a new node holding `content`, with `next` set to `NULL`. |
| `ft_lstadd_front` | Adds a node at the beginning of the list. |
| `ft_lstsize` | Counts the nodes of the list. |
| `ft_lstlast` | Returns the last node of the list. |
| `ft_lstadd_back` | Adds a node at the end of the list. |
| `ft_lstdelone` | Frees one node's content with `del`, then the node itself (not the next one). |
| `ft_lstclear` | Deletes and frees a node and all its successors, then sets the list pointer to `NULL`. |
| `ft_lstiter` | Applies `f` to the content of each node. |
| `ft_lstmap` | Builds a new list from the results of `f` applied to each node's content; uses `del` and cleans up if an allocation fails. |

### Technical choices

- No global variables.
- Helper functions needed to stay within the Norm (25 lines per function, 5 functions per file) are declared `static` to restrict their scope to their file (e.g. `int_len` in `ft_itoa`, `is_sep` and `copy_word` in `ft_split`).
- `ft_calloc` checks for multiplication overflow before allocating and returns `NULL` in that case.
- Allocating functions return `NULL` if an allocation fails, and `ft_split` / `ft_lstmap` free everything they already allocated before returning.
- Functions taking pointers or callbacks that the subject leaves unspecified (`ft_substr`, `ft_strjoin`, `ft_strtrim`, `ft_strmapi`, `ft_striteri`, `ft_lst*`) are protected against `NULL` arguments.
- `ft_substr` returns an empty string (and not `NULL`) when `start` is past the end of `s`.
- The `restrict` qualifier is not used in any prototype, and the code is not compiled with `-std=c99`.
- Everything lives at the root of the repository, and the library is built with `ar` (no `libtool`).

## Instructions

### Requirements

- A C compiler (`cc`), `make` and `ar`.

### Compilation

All the sources are compiled with `cc -Wall -Wextra -Werror`. From the root of the repository:

```bash
make          # builds libft.a
make clean    # removes the object files
make fclean   # removes the object files and libft.a
make re       # fclean + all
```

The Makefile does not relink: `libft.a` is only rebuilt when a source file or `libft.h` changes.

### Usage

Include the header in your code:

```c
#include "libft.h"
```

then compile your program against the library:

```bash
cc -Wall -Wextra -Werror main.c -I. -L. -lft -o my_program
```

Example:

```c
#include "libft.h"

int	main(void)
{
	char	*str;

	str = ft_strjoin("Hello, ", "42!");
	if (str == 0)
		return (1);
	ft_putendl_fd(str, 1);
	free(str);
	return (0);
}
```

## Resources

### References

- Manual pages: `man 3 <function>` for each reimplemented libc function (`strlen`, `memmove`, `strlcpy`, `calloc`, `atoi`, ...), `man 2 write`, `man 1 ar`.
- *The Norm* (version 4), 42 coding standard.
- *Libft* subject (version 19.3), 42.
- GNU Make manual.
- *The C Programming Language*, B. Kernighan and D. Ritchie.
- Documentation on glibc vs BSD libc differences (`strlcpy`, `strlcat`, `bzero` are not in glibc by default).

### Use of AI

AI (Claude, by Anthropic) was used for the following tasks only:

- **Writing this `README.md`**: drafting its structure and content from the project subject, the Norm and the project's source files.
- **A helper shell script** used on my own source files to remove `#include "libft.h"` lines that were not needed in a given file (checking that the file still compiles with `-Wall -Wextra -Werror` without it) and to collapse consecutive blank lines so the files stay Norm-compliant. This script is a development tool, it is not part of the submitted project.

AI was not used to write the library functions or the Makefile.
