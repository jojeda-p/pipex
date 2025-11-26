/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jojeda-p <jojeda-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 17:33:49 by jojeda-p          #+#    #+#             */
/*   Updated: 2025/10/30 17:19:10 by jojeda-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	main(int argc, char **argv, char **envp)
{
	pid_t	pid;
	t_pipex	pipex;

	if (argc != 5)
		return (1);
	pipex.infile_fd = get_infile(argv);
	pipex.outfile_fd = get_outfile(argv);
	if (pipe(pipex.fd) == -1)
		return (close_and_fail(&pipex));
	pid = fork();
	if (pid == 0)
		first_command(argv, envp, &pipex);
	else if (pid > 0)
	{
		pid = second_call_pid(argv, envp, &pipex, pid);
		if (pid < 0)
			return (close_and_fail(&pipex));
	}
	else
		return (close_and_fail(&pipex));
	return (0);
}
