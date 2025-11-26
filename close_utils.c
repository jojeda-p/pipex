/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   close_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jojeda-p <jojeda-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 15:33:42 by jojeda-p          #+#    #+#             */
/*   Updated: 2025/10/30 17:18:39 by jojeda-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	close_all(t_pipex *pipex)
{
	if (pipex->infile_fd >= 0)
		close(pipex->infile_fd);
	if (pipex->outfile_fd >= 0)
		close(pipex->outfile_fd);
	if (pipex->fd[0] >= 0)
		close(pipex->fd[0]);
	if (pipex->fd[1] >= 0)
		close(pipex->fd[1]);
}

int	close_and_fail(t_pipex *pipex)
{
	close_all(pipex);
	return (1);
}

void	close_and_wait(t_pipex *pipex, pid_t pid)
{
	close(pipex->fd[0]);
	close(pipex->fd[1]);
	waitpid(pid, NULL, 0);
}
