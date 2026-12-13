/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: totekin <totekin@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 07:50:11 by totekin           #+#    #+#             */
/*   Updated: 2026/12/13 07:59:09 by totekin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memchr(const void *s, int c, size_t n)
{
	size_t				i;
	const unsigned char	*s2;

	s2 = s;
	i = 0;
	while (i < n)
	{
		if ((unsigned char) s2[i] == (unsigned char)c)
			return ((unsigned char *)s2 + i);
		i++;
	}
	return (NULL);
}
