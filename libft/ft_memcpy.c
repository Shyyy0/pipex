/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcpy.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgremond <tgremond@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 12:08:14 by tgremond          #+#    #+#             */
/*   Updated: 2025/04/28 12:29:04 by tgremond         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memcpy(void *dst, const void *src, size_t n)
{
	char		*d;
	const char	*tsrc;

	d = (char *)dst;
	tsrc = (const char *)src;
	if (dst == src)
		return (0);
	while (n--)
		*d++ = *tsrc++;
	return (dst);
}
