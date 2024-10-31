#include "libft.h"

int ft_memcmp(const void *s1, const void *s2, size_t n)
{
    unsigned char *str1;
    unsigned char *str2;
    size_t i;
 
    if (n == 0)
    	return (0);
    /* converting s1 and s2 to unsigned char */   
    str1 = (unsigned char *)s1;
    str2 = (unsigned char *)s2;
    i = 0;
    /* same loop as strcmp */
    while ((str1[i] == str2[i]) && n - 1 > 0)
    {
    	i++;
	n--;
    }
    return ((int)(str1[i] - str2[i]));
}
