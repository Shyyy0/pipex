/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgremond <tgremond@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 21:26:45 by tgremond          #+#    #+#             */
/*   Updated: 2025/07/28 21:26:45 by tgremond         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	open_file(char *file, int mode, ...)
{
	int		fd;
	va_list	args;

	va_start(args, mode);
	if (mode == O_RDONLY)
		fd = open(file, mode);
	else
		fd = open(file, mode, va_arg(args, int));
	va_end(args);
	if (fd == -1)
		error_exit(file, 1);
	return (fd);
}
