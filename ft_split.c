#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char	*ft_strdup(const char *s)
{
	char	*ptrs;
	size_t	i;
	size_t	len;

	len = strlen(s);
	ptrs = malloc((sizeof(char) * (len + 1)));
	if (!ptrs)
		return (NULL);
	i = 0;
	while (i < len)
	{
		ptrs[i] = s[i];
		i++;
	}
	ptrs[i] = '\0';
	return (ptrs);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*ptrs;
	size_t	s_len;
	size_t	i;

	if (!s)
		return (NULL);
	s_len = strlen(s);
	if (start >= s_len)
		return (ft_strdup(""));
	if (len > s_len - start)
		len = s_len - start;
	ptrs = malloc ((sizeof(char)) * (len + 1));
	if (!ptrs)
		return (NULL);
	i = 0;
	while (i < len)
	{
		ptrs[i] = s[start + i];
		i++;
	}
	ptrs[i] = '\0';
	return (ptrs);
}

static size_t	ft_count_words(char const *s, char c)
{
	size_t	count;
	size_t	i;

	count = 0;
	i = 0;
	while (s[i] != '\0')
	{
		while (s[i] == c)
			i++;
		if (s[i] != '\0')
			count++;
		while (s[i] != '\0' && s[i] != c)
			i++;
	}
	return (count);
}

static char	**ft_free_all(char **arr, size_t i)
{
	while (i > 0)
	{
		i--;
		free(arr[i]);
	}
	free(arr);
	return (NULL);
}

static char	*ft_next_word(char const *s, char c, size_t *idx)
{
	size_t	start;
	size_t	len;

	while (s[*idx] == c)
		(*idx)++;
	start = *idx;
	len = 0;
	while (s[*idx] != '\0' && s[*idx] != c)
	{
		(*idx)++;
		len++;
	}
	return (ft_substr(s, start, len));
}

char	**ft_split(char const *s, char c)
{
	char	**res;
	size_t	words;
	size_t	i;
	size_t	idx;

	if (!s)
		return (NULL);
	words = ft_count_words(s, c);
	res = malloc(sizeof(char *) * (words + 1));
	if (!res)
		return (NULL);
	i = 0;
	idx = 0;
	while (i < words)
	{
		res[i] = ft_next_word(s, c, &idx);
		if (!res[i])
			return (ft_free_all(res, i));
		i++;
	}
	res[i] = NULL;
	return (res);
}

int	main(void)
{
	char	**words;
	size_t	i;

	words = ft_split("   Hello   42   Penang!   ", ' ');
	i = 0;
	while (words[i] != NULL)
	{
		printf("word[%zu]: '%s'\n", i, words[i]);
		free(words[i]);
		i++;
	}
	free(words);
	return (0);
}


