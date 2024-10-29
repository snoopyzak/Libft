#include "libft.h"

void    *ft_memmove(void *dst, const void *src, size_t len)
{
	unsigned char		*tmpdst;
	const unsigned char	*tmpsrc;
	size_t				i;

	if (!dst && !src)
		return (NULL);
	tmpdst = (unsigned char	*)dst;
	tmpsrc = (const unsigned char	*)src;
 	
	/* checking if the address of the destination is greater than the
     * address of the source, if that's the case we'll copy from end to
     * start
     */ 
    if (tmpdst > tmpsrc)
        while (len-- > 0)
            tmpdst[len] = tmpsrc[len];
    /* if the address of the destination is not greater than the address
     * of the source, we'll copy from start to end, like we're used to
     */
    else
    {
        while (i++ < len)
            tmpdst[i] = tmpsrc[i];
    }
    return (dst);
}