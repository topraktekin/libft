/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: totekin <totekin@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 15:19:39 by totekin           #+#    #+#             */
/*   Updated: 2026/12/18 03:29:28 by totekin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	count_words(char const *s, char c)
{
	size_t	i;
	size_t	words;
	int		stat;

	stat = 0;
	i = 0;
	words = 0;
	while (s[i])
	{
		if (s[i] != c && stat != 1)
		{
			stat = 1;
			words++;
		}
		if (s[i] == c && stat == 1)
		{
			stat = 0;
		}
		i++;
	}
	return (words);
}

static char	**free_all(char **result, size_t count)
{
	size_t	i;

	i = 0;
	while (i < count)
	{
		free(result[i]);
		i++;
	}
	free(result);
	return (NULL);
}

static char	**easy(char **d, char const *s, char c, size_t cw)
{
	size_t	w;
	size_t	i;
	size_t	start;

	w = 0;
	i = 0;
	while (w < cw)
	{
		while (s[i] == c)
			i++;
		start = i;
		while (s[i] != c && s[i])
			i++;
		d[w] = ft_substr(s, start, i - start);
		if (!d[w])
			return (free_all(d, w));
		w++;
	}
	d[w] = NULL;
	return (d);
}

char	**ft_split(char const *s, char c)
{
	size_t	cw;
	char	**d;

	if (!s)
		return (NULL);
	cw = count_words(s, c);
	d = malloc((cw + 1) * sizeof(char *));
	if (!d)
		return (NULL);
	return (easy(d, s, c, cw));
}
