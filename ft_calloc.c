#include "libft.h"

void	*ft_calloc(size_t nelem, size_t elsize)
{
	void	*arr;

	arr = (void *)malloc(nelem * elsize);
	if (arr == NULL)
		return (NULL);
	ft_bzero(arr, (nelem * elsize));
	return (arr);
}
