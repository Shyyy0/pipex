/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_puthex.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgremond <tgremond@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/09 14:43:54 by tgremond          #+#    #+#             */
/*   Updated: 2025/05/09 14:43:54 by tgremond         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_puthex(unsigned long long n, const char format)
{
	int		count;
	char	*base;

	count = 0;
	if (format == 'x')
	base = "0123456789abcdef";
	else if (format == 'X')
	base = "0123456789ABCDEF";
	else
		return (0);
	if (n == 0)
		return (ft_putchar('0'));
	if (n >= 16)
		count += ft_puthex(n / 16, format);
	count += ft_putchar(base[n % 16]);
	return (count);
}
