/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zaakrab <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/01 21:16:50 by zaakrab           #+#    #+#             */
/*   Updated: 2024/11/01 21:16:51 by zaakrab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ifchar(char c, char charset)
{
	if (c == charset)
		return (1);
	return (0);
}

static int	count_words(const char *string, char charset)
{
	int	count;
	int	i;

	count = 0;
	i = 0;
	while (string[i] != 0)
	{
		while (string[i] && ifchar(string[i], charset))
			i++;
		if (string[i] && !ifchar(string[i], charset))
			count++;
		while (string[i] && !ifchar(string[i], charset))
			i++;
	}
	return (count);
}

static char	*substring(const char *str, int first, int last)
{
	int		i;
	char	*sub;

	sub = (char *)malloc(sizeof(char) * (last - first + 1));
	if (sub == NULL)
		return (NULL);
	i = 0;
	while (first < last)
		sub[i++] = str[first++];
	sub[i] = 0;
	return (sub);
}

static void	free_strings(char **strs, int k)
{
	int	i;

	i = 0;
	while (i < k)
		free (strs[i++]);
	free(strs);
}

char	**ft_split(const char *s, char c)
{
	int		i[3];
	char	**strs;

	if (!s)
		return (NULL);
	strs = (char **)malloc(sizeof(char *) * (count_words(s, c) + 1));
	if (strs == NULL)
		return (NULL);
	i[0] = 0;
	i[2] = 0;
	while (i[2] < count_words(s, c))
	{
		while (s[i[0]] && ifchar(s[i[0]], c))
			i[0]++;
		i[1] = i[0];
		while (s[i[1]] && !ifchar(s[i[1]], c))
			i[1]++;
		strs[i[2]] = substring(s, i[0], i[1]);
		if (strs[i[2]] == NULL)
			return (free_strings(strs, i[2]), NULL);
		i[2]++;
		i[0] = i[1];
	}
	strs[i[2]] = NULL;
	return (strs);
}
