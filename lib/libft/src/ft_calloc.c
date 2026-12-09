/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: livliege <livliege@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/11 15:03:02 by livliege          #+#    #+#             */
/*   Updated: 2023/10/30 13:06:36 by livliege         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
DESCRIPTION
	The calloc() function allocates memory for an array of nmemb elements of
	size bytes each and returns a pointer to the allocated memory. The
	memory is set to zero. If nmemb or size is 0, then calloc() returns
	either NULL, or a unique pointer value that can later be successfully
	passed to free(). If the multiplication of nmemb and size would result
	in integer overflow, then calloc() returns an error.

RETURN VALUE
	The calloc() function returns a pointer to the allocated memory, which
	is suitably aligned for any built-in type. On error, it returns NULL.
*/

#include "libft.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	void	*ptr;

	if (size != 0 && (nmemb * size) / size != nmemb)
		return (NULL);
	ptr = malloc(nmemb * size);
	if (ptr == NULL)
		return (NULL);
	ft_bzero(ptr, (nmemb * size));
	return (ptr);
}
