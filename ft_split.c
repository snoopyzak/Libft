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

	if (!string)
		return (0);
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

	if (!str)
		return (NULL);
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
	int		i;
	int		l;
	int		k;
	char	**strs;

	strs = (char **)malloc(sizeof(char *) * (count_words(s, c) + 1));
	if (strs == NULL)
		return (NULL);
	i = 0;
	k = 0;
	while (k < count_words(s, c))
	{
		while (s[i] && ifchar(s[i], c))
			i++;
		l = i;
		while (s[l] && !ifchar(s[l], c))
			l++;
		strs[k] = substring(s, i, l);
		if (strs[k] == NULL)
			return (free_strings(strs, k), NULL);
		k++;
		i = l;
	}
	strs[k] = NULL;
	return (strs);
}
/*#include <stdio.h>
int main(void)
{
	int i = 0;
	char str[] = "hi,this ,is, a,test,strin,count,me,xd,";
	char **result;
	result = ft_split(str, ',');
	if (result == NULL)
	{

		printf("allocation for the resulting strings in main was incorrect xd.");
		return 1;

	}
	while (i < count_words(str, ',')) {

		printf("%s\n", result[i]);
		free(result[i]);
		i++;

	}
	free(result);
	return 0;
}*/
