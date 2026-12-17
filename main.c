/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: totekin <totekin@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 20:17:11 by totekin           #+#    #+#             */
/*   Updated: 2026/12/16 20:24:24 by totekin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	buyut(unsigned int i, char c)
{
	if (i % 2 == 0)
		c = ft_toupper(c);
	return (c);
}
#include <stdio.h>
int	main()
{
	char	*metin = "butestmetni";
	metin = ft_strmapi("butestmetni", buyut);
	printf("%s", metin);
}
