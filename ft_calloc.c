#include "libft.h"

void	*ft_calloc(size_t nelem, size_t size)
{
	void	*arr;

	if (size != 0 && nelem > SIZE_MAX / size)
		return (NULL);
	arr = (void *)malloc(nelem * size);
	if (arr == NULL)
		return (NULL);
	ft_bzero(arr, (nelem * size));
	return (arr);
}
