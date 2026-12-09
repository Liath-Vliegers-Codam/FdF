/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcpy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: livliege <livliege@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/03 18:51:06 by livliege          #+#    #+#             */
/*   Updated: 2023/10/29 16:03:08 by livliege         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
DESCRIPTION
	The strlcpy() function copies up to size - 1 characters from the
	NUL-terminated string src to dst, NUL-terminating the result (as long
	as size is larger than 0). Note that a byte for the NUL should be
	included in size.

RETURN VALUES
	The strlcpy() function returns the total length of the string it tried
	to create. For strlcpy() that means the length of src. While this may
	seem somewhat confusing, it was done to make truncation detection
	simple.
*/

#include "libft.h"

size_t	ft_strlcpy(char *dst, const char *src, size_t size)
{
	size_t	i;

	if (size == 0)
		return (ft_strlen(src));
	i = 0;
	while (src[i] != '\0' && i < size)
	{
		dst[i] = src[i];
		i++;
	}
	if (i == size)
		dst[i - 1] = '\0';
	else
		dst[i] = '\0';
	while (src[i] != '\0')
		i++;
	return (i);
}
