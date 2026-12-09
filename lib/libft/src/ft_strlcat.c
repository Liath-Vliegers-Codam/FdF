/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: livliege <livliege@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/03 18:51:01 by livliege          #+#    #+#             */
/*   Updated: 2023/10/30 12:28:07 by livliege         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
DESCRIPTION
	The strlcat() function appends the NUL-terminated string src to the end
	of dst. It will append at most size - strlen(dst) - 1 bytes,
	NUL-terminating the result (as long as there is at least one byte free
	in dst). Both src and dst must be NUL-terminated.

RETURN VALUES
	The strlcat() function returns the total length of the string it tried
	to create. For strlcat() that means the initial length of dst plus the
	length of src.

	Note, however, that if strlcat() traverses size characters without
	finding a NUL, the length of the string is considered to be size and the
	destination string will not be NUL-terminated (since there was no space
	for the NUL).
*/

#include "libft.h"

size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	while (dst[i] != '\0' && i < size)
		i++;
	while ((src[j] != '\0') && ((i + j + 1) < size))
	{
		dst[i + j] = src[j];
		j++;
	}
	if (i != size)
		dst[i + j] = '\0';
	return (i + ft_strlen(src));
}
