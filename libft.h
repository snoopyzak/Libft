#ifndef LIBFT_H

# define LIBFT_H

#include <stddef.h>

int 	ft_atoi(char *str);
void    ft_putchar(char c);
void    ft_putstr(char  *str);
char    *ft_strcat(char *dest, char *str);
char    *strchr(const char *s, int c);
char    *ft_strcpy(char *dest, char *src);
char    *ft_strdup(char *str);
size_t 	ft_strlen(const char  *str);
char	*ft_strncpy(char *dest, char *src, int n);

#endif