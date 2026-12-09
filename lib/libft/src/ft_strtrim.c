/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: livliege <livliege@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/13 18:14:54 by marvin            #+#    #+#             */
/*   Updated: 2023/10/28 18:23:41 by livliege         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
DESCRIPTION
	The ft_strtrim() function allocates (with malloc(3)) and returns a copy
	of s1 with all characters that appear in set removed from the beginning
	and the end of the string.

RETURN VALUE
	The ft_strtrim() function returns a pointer to the trimmed string, or
	NULL if s1 or set is NULL or the allocation fails.
*/

#include "libft.h"

char	*ft_strtrim(char const *s1, char const *set)
{
	int		i;
	int		j;
	int		len;
	char	*trimmed_str;

	if (s1 == NULL || set == NULL)
		return (NULL);
	i = 0;
	j = ft_strlen(s1) - 1;
	while (s1[i] != '\0' && ft_strchr(set, s1[i]))
		i++;
	while (j > i && ft_strchr(set, s1[j]))
		j--;
	len = (j - i + 1);
	trimmed_str = ft_substr(s1, i, len);
	if (trimmed_str == NULL)
		return (NULL);
	return (trimmed_str);
}
