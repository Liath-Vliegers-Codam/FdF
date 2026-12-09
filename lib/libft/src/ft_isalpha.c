/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isalpha.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: livliege <livliege@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/03 19:08:48 by livliege          #+#    #+#             */
/*   Updated: 2023/10/29 15:56:33 by livliege         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
DESCRIPTION
	isalpha() checks for an alphabetic character; in the standard "C"
	locale, it is equivalent to (isupper(c) || islower(c)). In some locales,
	there may be additional characters for which isalpha() is true—letters
	which are neither uppercase nor lowercase.

RETURN VALUE
	The values returned are nonzero if the character c falls into the tested
	class, and zero if not.
*/

#include "libft.h"

int	ft_isalpha(int c)
{
	if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))
		return (1024);
	else
		return (0);
}
