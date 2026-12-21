/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: totekin <totekin@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 18:53:34 by totekin           #+#    #+#             */
/*   Updated: 2026/12/18 18:59:47 by totekin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstclear(t_list **lst, void (*del)(void *))
{
	t_list	*lucky;

	if (!lst || !del)
		return ;
	while (*lst)
	{
		lucky = (*lst)->next;
		ft_lstdelone(*lst, del);
		*lst = lucky;
	}
}
