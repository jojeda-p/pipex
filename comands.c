/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   comands.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jojeda-p <jojeda-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 15:37:12 by jojeda-p          #+#    #+#             */
/*   Updated: 2025/10/30 17:18:44 by jojeda-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

pid_t	second_call_pid(char **argv, char **envp, t_pipex *pipex, pid_t pid)
{
	pid = fork();
	if (pid == 0)
		last_command(argv, envp, pipex);
	else if (pid > 0)
		close_and_wait(pipex, pid);
	return (pid);
}

void	first_command(char **argv, char **envp, t_pipex *pipex)
{
	char	**string;
	char	*path;

	dup2(pipex->infile_fd, STDIN_FILENO);
	dup2(pipex->fd[1], STDOUT_FILENO);
	close_all(pipex);
	string = ft_split(argv[2], ' ');
	if (!string)
		exit(1);
	path = complete_path(envp, string[0]);
	if (!path)
	{
		perror("Command not found");
		free_array(string);
		exit(127);
	}
	execve(path, string, envp);
	perror("execve");
	free(path);
	free_array(string);
	exit(1);
}

void	last_command(char **argv, char **envp, t_pipex *pipex)
{
	char	**string;
	char	*path;

	dup2(pipex->fd[0], STDIN_FILENO);
	dup2(pipex->outfile_fd, STDOUT_FILENO);
	close_all(pipex);
	string = ft_split(argv[3], ' ');
	if (!string)
		exit(1);
	path = complete_path(envp, string[0]);
	if (!path)
	{
		perror("Command not found");
		free_array(string);
		exit(127);
	}
	execve(path, string, envp);
	perror("execve");
	free(path);
	free_array(string);
	exit(1);
}
