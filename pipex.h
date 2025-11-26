/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jojeda-p <jojeda-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 10:59:28 by jojeda-p          #+#    #+#             */
/*   Updated: 2025/10/30 17:22:55 by jojeda-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdio.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <fcntl.h>

typedef struct s_pipex
{
	int		infile_fd;
	int		outfile_fd;
	int		fd[2];
}	t_pipex;

char	**ft_split(char const *s, char c);
void	*ft_memcpy(void *dest, const void *src, size_t n);
char	*ft_strjoin(char const *s1, char const *s2);
size_t	ft_strlen(const char *s);
char	*complete_path(char **envp, char *argv);
void	free_array(char **array);
int		close_and_fail(t_pipex *pipex);
int		get_infile(char **argv);
int		get_outfile(char **argv);
void	close_all(t_pipex *pipex);
int		close_and_fail(t_pipex *pipex);
void	close_and_wait(t_pipex *pipex, pid_t pid);
void	first_command(char **argv, char **envp, t_pipex *pipex);
void	last_command(char **argv, char **envp, t_pipex *pipex);
pid_t	second_call_pid(char **argv, char **envp, t_pipex *pipex, pid_t pid);