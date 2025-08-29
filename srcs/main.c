/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgremond <tgremond@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 21:34:19 by tgremond          #+#    #+#             */
/*   Updated: 2025/07/28 20:28:01 by tgremond         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	main(int argc, char **argv, char **envp)
{
	int	status;

	if (argc != 5)
	{
		ft_putstr_fd("Usage: ./pipex file1 cmd1 cmd2 file2\n", 2);
		exit(EXIT_FAILURE);
	}
	status = pipex(argv, envp);
	return (status);
}

int	pipex(char **argv, char **envp)
{
	int		pipefd[2];
	pid_t	pid1;
	pid_t	pid2;
	int		status1;
	int		status2;

	if (pipe(pipefd) == -1)
		error_exit("pipe", EXIT_FAILURE);
	pid1 = fork();
	if (pid1 == -1)
		error_exit("fork", EXIT_FAILURE);
	if (pid1 == 0)
		first_child(argv, envp, pipefd);
	pid2 = fork();
	if (pid2 == -1)
		error_exit("fork", EXIT_FAILURE);
	if (pid2 == 0)
		second_child(argv, envp, pipefd);
	close(pipefd[0]);
	close(pipefd[1]);
	waitpid(pid1, &status1, 0);
	waitpid(pid2, &status2, 0);
	if (WIFEXITED(status2))
		return (WEXITSTATUS(status2));
	return (1);
}

void	first_child(char **argv, char **envp, int *pipefd)
{
	int	infile;

	close(pipefd[0]);
	infile = open_file(argv[1], O_RDONLY);
	if (dup2(infile, STDIN_FILENO) == -1)
		error_exit("dup2 infile", EXIT_FAILURE);
	if (dup2(pipefd[1], STDOUT_FILENO) == -1)
		error_exit("dup2 pipefd[1]", EXIT_FAILURE);
	close(pipefd[1]);
	close(infile);
	exec_cmd(argv[2], envp);
}

void	second_child(char **argv, char **envp, int *pipefd)
{
	int	outfile;

	close(pipefd[1]);
	outfile = open_file(argv[4], O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (dup2(pipefd[0], STDIN_FILENO) == -1)
		error_exit("dup2 infile", EXIT_FAILURE);
	if (dup2(outfile, STDOUT_FILENO) == -1)
		error_exit("dup2 pipefd[1]", EXIT_FAILURE);
	close(pipefd[0]);
	close(outfile);
	exec_cmd(argv[3], envp);
}
