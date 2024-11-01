#include "libft.h"

char	*ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t	i;
	size_t	j;

	if (!big && !len)
		return (0);
	i = 0;
	if (!little || little == big)
		return ((char *)big);
	while (big[i] != 0)
	{
		j = 0;
		while (big[i + j] == little[j] && (i + j) < len)
		{
			if (big[i + j] == 0 && little[j] == 0)
				return ((char *) &big[i]);
			j++;
		}
		if (little[j] == 0)
			return ((char *)(big + i));
		i++;
	}
	return (0);
}
