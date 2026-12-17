/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: totekin <totekin@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 01:30:02 by totekin           #+#    #+#             */
/*   Updated: 2026/12/16 01:44:49 by totekin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t	i;
	size_t	result_l;
	char	*result;

	if (!s)
		return (NULL);
	if (start >= ft_strlen(s))
		return (ft_strdup(""));
	if (len > ft_strlen(s) - start)
		len = ft_strlen(s) - start;
	result = malloc(len * sizeof(char) + 1);
	if (!result)
		return (NULL);
	result_l = 0;
	i = (size_t)start;
	while (s[i] && result_l < len)
	{
		result[result_l] = s[i];
		i++;
		result_l++;
	}
	result[result_l] = '\0';
	return (result);
}
