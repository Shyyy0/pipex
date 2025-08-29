/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgremond <tgremond@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/20 16:36:10 by tgremond          #+#    #+#             */
/*   Updated: 2025/05/20 16:36:10 by tgremond         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*get_next_line(int fd)
{
	static t_glist	*stash = NULL;
	char			*line;
	int				readed;

	readed = 1;
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	line = NULL;
	read_and_stash(fd, &stash, readed);
	if (stash == NULL)
		return (NULL);
	extract_line(stash, &line);
	clean_stash(&stash);
	if (!line || line[0] == '\0')
	{
		free_stash(stash);
		stash = NULL;
		free(line);
		return (NULL);
	}
	return (line);
}

/*Ajoute des caracteres a la stash */
void	read_and_stash(int fd, t_glist **stash, int readed)
{
	char	*buf;

	while (!found_newline(*stash) && readed != 0)
	{
		buf = malloc(sizeof(char) * (BUFFER_SIZE + 1));
		if (buf == NULL)
			return ;
		readed = (int)read(fd, buf, BUFFER_SIZE);
		if (readed == -1)
		{
			free(buf);
			free_stash(*stash);
			*stash = NULL;
			return ;
		}
		if (*stash == NULL && readed == 0)
		{
			free(buf);
			return ;
		}
		buf[readed] = '\0';
		add_to_stash(stash, buf, readed);
		free(buf);
	}
}

/*ajoute notre buffer a la fin de la stash*/
void	add_to_stash(t_glist **stash, char *buf, int readed)
{
	int			i;
	t_glist		*last;
	t_glist		*new_node;

	new_node = malloc(sizeof(t_glist));
	if (new_node == NULL)
		return ;
	new_node->next = NULL;
	new_node->content = malloc(sizeof(char) * (readed + 1));
	if (new_node->content == NULL)
		return ;
	i = 0;
	while (buf[i] && i < readed)
	{
		new_node->content[i] = buf[i];
		i++;
	}
	new_node->content[i] = '\0';
	if (*stash == NULL)
	{
		*stash = new_node;
		return ;
	}
	last = ft_lst_get_last(*stash);
	last->next = new_node;
}

/*prend les caracteres de la stash et les stocks et s arrete a chaque \n*/
void	extract_line(t_glist *stash, char **line)
{
	int		i;
	int		j;

	if (stash == NULL)
		return ;
	generate_line(line, stash);
	if (*line == NULL)
		return ;
	j = 0;
	while (stash)
	{
		i = 0;
		while (stash->content[i])
		{
			if (stash->content[i] == '\n')
			{
				(*line)[j++] = stash->content[i];
				break ;
			}
			(*line)[j++] = stash->content[i++];
		}
		stash = stash->next;
	}
	(*line)[j] = '\0';
}

/*clear la stash des caractere deja transmis de facon a garder que ceux non 
print dans la stash static*/
void	clean_stash(t_glist **stash)
{
	t_glist		*last;
	t_glist		*clean;
	int			i;
	int			j;

	clean = malloc(sizeof(t_glist));
	if (*stash == NULL || clean == NULL)
		return ;
	clean->next = NULL;
	last = ft_lst_get_last(*stash);
	i = 0;
	while (last->content[i] && last->content[i] != '\n')
		i++;
	if (last->content && last->content[i] == '\n')
		i++;
	clean->content = malloc(sizeof(char) * ((ft_strlen_const(last->content) - i)
				+ 1));
	if (clean->content == NULL)
		return ;
	j = 0;
	while (last->content[i])
		clean->content[j++] = last->content[i++];
	clean->content[j] = '\0';
	free_stash(*stash);
	*stash = clean;
}
