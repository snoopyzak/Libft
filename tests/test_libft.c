/*
 * Checks Libft against the C library.
 * Build and run (from the repository root):
 *   cc -g -fsanitize=address,undefined -I. tests/test_libft.c ft_*.c -o test_libft && ./test_libft
 */
#include "libft.h"
#include <ctype.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int	g_failures;

#define CHECK(cond, name) \
	do { if (!(cond)) { printf("FAIL: %s (%s:%d)\n", name, __FILE__, __LINE__); g_failures++; } } while (0)

static int	sign(int x) { return (x > 0) - (x < 0); }

static void	no_free(void *content) { (void)content; }

static void	free_split(char **tab)
{
	for (size_t i = 0; tab && tab[i]; i++)
		free(tab[i]);
	free(tab);
}

static void	test_ctype(void)
{
	for (int c = -1; c < 256; c++)
	{
		CHECK(!!ft_isalpha(c) == !!isalpha(c), "ft_isalpha");
		CHECK(!!ft_isdigit(c) == !!isdigit(c), "ft_isdigit");
		CHECK(!!ft_isalnum(c) == !!isalnum(c), "ft_isalnum");
		CHECK(!!ft_isascii(c) == !!isascii(c), "ft_isascii");
		CHECK(!!ft_isprint(c) == !!isprint(c), "ft_isprint");
		CHECK(ft_toupper(c) == toupper(c), "ft_toupper");
		CHECK(ft_tolower(c) == tolower(c), "ft_tolower");
	}
}

static void	test_atoi_itoa(void)
{
	const char	*in[] = {"0", "-0", "42", "  -42x", "+7", "--3", "+-3",
		"\t\n\v\f\r 12", "2147483647", "-2147483648", "", NULL};
	const int	nums[] = {0, 1, -1, 9, 10, -10, 12345, INT_MAX, INT_MIN};
	char		expected[16];
	char		*s;

	for (int i = 0; in[i]; i++)
		CHECK(ft_atoi(in[i]) == atoi(in[i]), in[i]);
	for (size_t i = 0; i < sizeof(nums) / sizeof(*nums); i++)
	{
		snprintf(expected, sizeof(expected), "%d", nums[i]);
		s = ft_itoa(nums[i]);
		CHECK(s && strcmp(s, expected) == 0, "ft_itoa");
		free(s);
	}
}

static void	test_mem(void)
{
	char	a[20] = "hello world";
	char	b[20] = "hello world";
	char	*p;

	ft_memmove(a + 2, a, 9);
	CHECK(memcmp(a, "hehello wor", 11) == 0, "ft_memmove overlap forward");
	ft_memmove(b, b + 2, 9);
	CHECK(memcmp(b, "llo world", 9) == 0, "ft_memmove overlap backward");
	CHECK(sign(ft_memcmp("a\200", "a\0", 2)) == sign(memcmp("a\200", "a\0", 2)), "ft_memcmp unsigned");
	CHECK(ft_memchr(a, 'w' + 256, 11) == memchr(a, 'w' + 256, 11), "ft_memchr int converted to unsigned char");
	p = ft_calloc(4, 4);
	CHECK(p && memcmp(p, "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0", 16) == 0, "ft_calloc zeroes");
	free(p);
	p = ft_calloc(SIZE_MAX, 2);
	CHECK(p == NULL, "ft_calloc overflow");
	free(p);
}

static void	test_str(void)
{
	const char	*x = "abc";
	char		d[10];
	char		d2[10] = "ab";
	char		*nonul;

	CHECK(ft_strlen("hello") == 5, "ft_strlen");
	CHECK(ft_strncmp("abc", "abd", 2) == 0, "ft_strncmp prefix");
	CHECK(ft_strncmp("abc", "abd", 3) < 0, "ft_strncmp less");
	CHECK(ft_strncmp("abc", "abc", 0) == 0, "ft_strncmp n=0");
	CHECK(sign(ft_strncmp("a\200", "a", 2)) == sign(strncmp("a\200", "a", 2)), "ft_strncmp unsigned");
	/* must not read past n bytes */
	nonul = malloc(3);
	memcpy(nonul, "abc", 3);
	CHECK(ft_strncmp(nonul, nonul, 3) == 0, "ft_strncmp stops at n");
	free(nonul);
	CHECK(ft_strlcpy(d, "hello world", 5) == 11 && strcmp(d, "hell") == 0, "ft_strlcpy");
	CHECK(ft_strlcat(d2, "cdefghijkl", 6) == 12 && strcmp(d2, "abcde") == 0, "ft_strlcat");
	CHECK(ft_strchr(x, '\0') == x + 3, "ft_strchr nul");
	CHECK(ft_strrchr(x, '\0') == x + 3, "ft_strrchr nul");
	CHECK(ft_strchr(x, 'a' + 256) == x, "ft_strchr int converted to char");
	CHECK(ft_strnstr("hello", "lo", 4) == NULL, "ft_strnstr len");
	CHECK(ft_strnstr("hello", "lo", 5) != NULL, "ft_strnstr found");
}

static void	test_alloc_str(void)
{
	char	*s;
	char	**sp;

	s = ft_substr("hello", 10, 3);
	CHECK(s && strcmp(s, "") == 0, "ft_substr start past end");
	free(s);
	s = ft_substr("hello", 1, 100);
	CHECK(s && strcmp(s, "ello") == 0, "ft_substr long len");
	free(s);
	s = ft_strjoin("foo", "bar");
	CHECK(s && strcmp(s, "foobar") == 0, "ft_strjoin");
	free(s);
	s = ft_strtrim("  xx  ", " ");
	CHECK(s && strcmp(s, "xx") == 0, "ft_strtrim");
	free(s);
	s = ft_strtrim("   ", " ");
	CHECK(s && strcmp(s, "") == 0, "ft_strtrim all");
	free(s);
	sp = ft_split("  a  bb c ", ' ');
	CHECK(sp && strcmp(sp[0], "a") == 0 && strcmp(sp[1], "bb") == 0
		&& strcmp(sp[2], "c") == 0 && sp[3] == NULL, "ft_split");
	free_split(sp);
	sp = ft_split("", ' ');
	CHECK(sp && sp[0] == NULL, "ft_split empty");
	free_split(sp);
}

static void	test_list(void)
{
	int		v[3] = {1, 2, 3};
	t_list	*lst;

	lst = ft_lstnew(&v[1]);
	ft_lstadd_front(&lst, ft_lstnew(&v[0]));
	ft_lstadd_back(&lst, ft_lstnew(&v[2]));
	CHECK(ft_lstsize(lst) == 3, "ft_lstsize");
	CHECK(*(int *)ft_lstlast(lst)->content == 3, "ft_lstlast");
	ft_lstclear(&lst, no_free);
	CHECK(lst == NULL, "ft_lstclear");
}

int	main(void)
{
	test_ctype();
	test_atoi_itoa();
	test_mem();
	test_str();
	test_alloc_str();
	test_list();
	if (g_failures)
	{
		printf("%d check(s) failed\n", g_failures);
		return (1);
	}
	printf("all checks passed\n");
	return (0);
}
