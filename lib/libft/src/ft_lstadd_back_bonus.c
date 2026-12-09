/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_back_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: livliege <livliege@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/30 18:28:41 by livliege          #+#    #+#             */
/*   Updated: 2023/10/30 18:28:45 by livliege         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
DESCRIPTION
	The ft_lstadd_back() function adds the node new at the end of the list.
	If the list is empty, new becomes the first node. If lst or new is NULL,
	nothing is done.

RETURN VALUE
	None.
*/

#include "libft.h"

void	ft_lstadd_back(t_list **lst, t_list *new)
{
	t_list	*new_node;
	t_list	*last;

	if (lst == NULL || new == NULL)
		return ;
	new_node = new;
	if (*lst == NULL)
	{
		*lst = new_node;
		return ;
	}
	else
	{
		last = *lst;
		while (last->next != NULL)
			last = last->next;
		last->next = new_node;
		return ;
	}
}
