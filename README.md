# Libft

![Language](https://img.shields.io/badge/language-C-blue)
![School](https://img.shields.io/badge/1337-42%20Network-black)
[![CI](https://github.com/snoopyzak/Libft/actions/workflows/ci.yml/badge.svg)](https://github.com/snoopyzak/Libft/actions/workflows/ci.yml)

My own C standard library, written from scratch. It was the first project of the 42 common core, and I reused it in every C project after it.

## Overview

`libft` re-implements a set of libc functions and adds string, memory and linked-list helpers that libc lacks. It is written to the 42 Norm, the school's strict coding standard: at most 25 lines per function, no `for` loops, no global variables. It builds with `-Wall -Wextra -Werror` and never leaks memory.

## Contents

| Category | Functions |
| --- | --- |
| **Character checks** | `ft_isalpha` `ft_isdigit` `ft_isalnum` `ft_isascii` `ft_isprint` `ft_toupper` `ft_tolower` |
| **Memory** | `ft_memset` `ft_bzero` `ft_memcpy` `ft_memmove` `ft_memchr` `ft_memcmp` `ft_calloc` |
| **Strings (libc)** | `ft_strlen` `ft_strlcpy` `ft_strlcat` `ft_strchr` `ft_strrchr` `ft_strncmp` `ft_strnstr` `ft_strdup` `ft_atoi` |
| **Strings (extra)** | `ft_substr` `ft_strjoin` `ft_strtrim` `ft_split` `ft_itoa` `ft_strmapi` `ft_striteri` |
| **File descriptors** | `ft_putchar_fd` `ft_putstr_fd` `ft_putendl_fd` `ft_putnbr_fd` |
| **Linked lists** (bonus) | `ft_lstnew` `ft_lstadd_front` `ft_lstadd_back` `ft_lstsize` `ft_lstlast` `ft_lstdelone` `ft_lstclear` `ft_lstiter` `ft_lstmap` |

## Build

```bash
make          # builds libft.a
make bonus    # adds the linked-list functions
make clean    # removes object files
make fclean   # removes object files and libft.a
```

## Tests

`tests/test_libft.c` checks the functions against the C library. It runs under AddressSanitizer and UBSan, so it also catches out-of-bounds reads and undefined behavior. CI runs it on every push.

```bash
cc -g -fsanitize=address,undefined -I. tests/test_libft.c ft_*.c -o test_libft && ./test_libft
```

## Usage

```c
#include "libft.h"

int main(void)
{
    char **words = ft_split("hello from libft", ' ');
    for (int i = 0; words[i]; i++)
        ft_putendl_fd(words[i], 1);
}
```

```bash
cc main.c -L. -lft -o demo
```

## What I learned

- How libc functions behave in edge cases (overlapping `memmove`, `strlcat` return values, `atoi` overflow)
- Manual memory management and cleaning up after a failed allocation, as in `ft_split`
- Building static libraries with `ar` and writing Makefiles that only rebuild what changed
