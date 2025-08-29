/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bzero.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgremond <tgremond@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 11:51:24 by tgremond          #+#    #+#             */
/*   Updated: 2025/05/05 15:51:55 by tgremond         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_bzero(void *s, size_t n)
{
	unsigned char	*vs;
	size_t			i;

	vs = (unsigned char *)s;
	i = 0;
	while (i < n)
	{
		vs[i] = 0;
		i++;
	}
}
