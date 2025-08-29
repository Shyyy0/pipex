/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgremond <tgremond@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 12:17:54 by tgremond          #+#    #+#             */
/*   Updated: 2025/05/05 15:59:18 by tgremond         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memmove(void *dest, const void *src, size_t n)
{
	char		*d;
	const char	*tsrc;

	if (!dest && !src)
		return (NULL);
	d = (char *)dest;
	tsrc = (const char *)src;
	if (tsrc < d)
	{
		while (n--)
		d[n] = tsrc[n];
	}
	else
	{
		while (n--)
			*d++ = *tsrc++;
	}
	return (dest);
}
