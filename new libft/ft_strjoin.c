#include "libft.h"

char	*ft_strjoin(const char *s1, const char *s2)
{
	char	*result;
	int		i;
	int		j;
	int		s1_len;
	int		s2_len;

	s1_len = ft_strlen(s1);
	s2_len = ft_strlen(s2);
	result = (char	*)malloc(sizeof(char) * (s1_len+s2_len + 1));
	if (!result)
		return (NULL);
	i = 0;
	while (i<s1_len)
	{
		result[i] = s1[i];
		i++;
	}
	j = 0;
	while (j<s2_len)
		result[i++] = s2[j++];
	result[i] = 0;
	return (result);
}