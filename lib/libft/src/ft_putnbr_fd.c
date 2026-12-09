/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: livliege <livliege@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/21 17:55:26 by livliege          #+#    #+#             */
/*   Updated: 2023/10/29 15:57:50 by livliege         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
DESCRIPTION
	The ft_putnbr_fd() function writes the integer n in base 10 to the file
	descriptor fd. Negative numbers are handled, including INT_MIN.

RETURN VALUE
	None.
*/

#include "libft.h"

void	print_number_recurcive(long nb, int fd)
{
	int	digit;

	digit = nb % 10 + '0';
	if (nb == 0)
	{
		return ;
	}
	print_number_recurcive((nb / 10), fd);
	write(fd, &digit, 1);
}

void	ft_putnbr_fd(int n, int fd)
{
	long	nb;

	nb = (long)n;
	if (nb == 0)
	{
		write(fd, "0", 1);
		return ;
	}
	if (nb < 0)
	{
		write(fd, "-", 1);
		nb *= -1;
	}
	print_number_recurcive(nb, fd);
}
