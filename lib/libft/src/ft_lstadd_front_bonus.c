/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_front_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: livliege <livliege@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/30 18:28:52 by livliege          #+#    #+#             */
/*   Updated: 2023/10/30 18:28:54 by livliege         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
DESCRIPTION
	The ft_lstadd_front() function adds the node new at the beginning of the
	list, and updates *lst to point to it. If lst or new is NULL, nothing is
	done.

RETURN VALUE
	None.
*/

#include "libft.h"

void	ft_lstadd_front(t_list **lst, t_list *new)
{
	t_list	*new_node;

	if (lst == NULL || new == NULL)
		return ;
	new_node = new;
	if (new_node == NULL)
		return ;
	new_node->next = *lst;
	*lst = new_node;
}
