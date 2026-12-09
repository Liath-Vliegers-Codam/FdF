/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: livliege <livliege@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/11 15:46:16 by livliege          #+#    #+#             */
/*   Updated: 2023/10/29 10:53:53 by livliege         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
DESCRIPTION
	The ft_itoa() function allocates (with malloc(3)) and returns a string
	representing the integer n in base 10. Negative numbers are handled,
	including INT_MIN.

RETURN VALUE
	The ft_itoa() function returns a pointer to the new string, or NULL if
	the allocation fails.
*/

#include "libft.h"

char	*converter(int n, char *str, size_t n_len)
{
	long	num;

	num = n;
	if (n < 0)
	{
		num *= -1;
		str[0] = '-';
	}
	str[n_len] = '\0';
	n_len -= 1;
	while (num != 0)
	{
		str[n_len] = (num % 10 + '0');
		num /= 10;
		n_len--;
	}
	return (str);
}

char	*ft_itoa(int n)
{
	size_t	n_len;
	long	num;
	char	*str;

	n_len = 0;
	num = n;
	while (num != 0)
	{
		n_len++;
		num /= 10;
	}
	if (n == 0)
	{
		str = ft_strdup("0");
		return (str);
	}
	if (n < 0)
		n_len += 1;
	str = (char *)malloc(n_len + 1);
	if (str == NULL)
		return (NULL);
	else
		str = converter(n, str, n_len);
	return (str);
}
