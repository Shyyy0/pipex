/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgremond <tgremond@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 22:25:44 by tgremond          #+#    #+#             */
/*   Updated: 2025/07/28 20:10:19 by tgremond         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	exec_cmd(char *cmd, char **envp)
{
	char	**args;
	char	*path;

	args = ft_split(cmd, ' ');
	if (!args)
		error_exit("malloc", EXIT_FAILURE);
	if (!args[0] || !*args[0])
	{
		free_tab(args);
		error_exit("command not found", 127);
	}
	path = get_cmd_path(args[0], envp);
	if (!path)
	{
		free_tab(args);
		error_exit("command not found", 127);
	}
	if (execve(path, args, envp) == -1)
	{
		free(path);
		free_tab(args);
		error_exit("execve", EXIT_FAILURE);
	}
}

static char	*find_path(char **paths, char *cmd)
{
	int		i;
	char	*path;
	char	*full_path;

	i = 0;
	while (paths[i])
	{
		path = ft_strjoin(paths[i], "/");
		full_path = ft_strjoin(path, cmd);
		free(path);
		if (access(full_path, X_OK) == 0)
			return (full_path);
		free(full_path);
		i++;
	}
	return (NULL);
}

char	*get_cmd_path(char *cmd, char **envp)
{
	int		i;
	char	**paths;
	char	*result;

	i = 0;
	while (envp[i])
	{
		if (ft_strncmp(envp[i], "PATH=", 5) == 0)
			break ;
		i++;
	}
	if (!envp[i])
		return (NULL);
	paths = ft_split(envp[i] + 5, ':');
	result = find_path(paths, cmd);
	free_tab(paths);
	return (result);
}

void	error_exit(char *msg, int exit_code)
{
	if (errno)
		perror(msg);
	else
		ft_putstr_fd(msg, 2);
	exit(exit_code);
}

void	free_tab(char **tab)
{
	int	i;

	i = 0;
	while (tab[i])
		free(tab[i++]);
	free(tab);
}
