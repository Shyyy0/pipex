/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgremond <tgremond@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/25 16:53:25 by tgremond          #+#    #+#             */
/*   Updated: 2025/05/05 15:56:34 by tgremond         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memset(void *pointer, int value, size_t count)
{
	size_t			i;
	unsigned char	*vpointer;

	vpointer = (unsigned char *)pointer;
	i = 0;
	while (i < count)
	{
		vpointer[i] = (unsigned char)value;
		i++;
	}
	return (pointer);
}
