/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgremond <tgremond@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 01:56:01 by tgremond          #+#    #+#             */
/*   Updated: 2025/05/16 01:56:01 by tgremond         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_strlen_const(const char *s)
{
	int	len;

	len = 0;
	while (*(s++))
		len++;
	return (len);
}

int	found_newline(t_glist *stash)
{
	int		i;
	t_glist	*current;

	if (stash == NULL)
		return (0);
	current = ft_lst_get_last(stash);
	i = 0;
	while (current->content[i])
	{
		if (current->content[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}

t_glist	*ft_lst_get_last(t_glist *stash)
{
	t_glist	*current;

	current = stash;
	while (current && current->next)
		current = current->next;
	return (current);
}

void	generate_line(char **line, t_glist *stash)
{
	int	i;
	int	len;

	len = 0;
	while (stash)
	{
		i = 0;
		while (stash->content[i])
		{
			if (stash->content[i] == '\n')
			{
				len++;
				break ;
			}
			len++;
			i++;
		}
		stash = stash->next;
	}
	*line = malloc(sizeof(char) * (len + 1));
}

void	free_stash(t_glist *stash)
{
	t_glist	*current;
	t_glist	*next;

	current = stash;
	while (current)
	{
		free(current->content);
		next = current->next;
		free(current);
		current = next;
	}
}
