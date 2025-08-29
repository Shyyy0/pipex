/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgremond <tgremond@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 21:37:01 by tgremond          #+#    #+#             */
/*   Updated: 2025/07/28 21:23:03 by tgremond         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <stdio.h>
# include <errno.h>
# include <string.h>
# include "../libft/libft.h"

int		pipex(char **argv, char **envp);
void	exec_cmd(char *cmd, char **envp);
char	*get_cmd_path(char *cmd, char **envp);
void	first_child(char **argv, char **envp, int *pipefd);
void	second_child(char **argv, char **envp, int *pipefd);
void	error_exit(char *msg, int exit_code);
void	free_tab(char **tab);
int		open_file(char *file, int mode, ...);
void	here_doc(char *limiter);

#endif
