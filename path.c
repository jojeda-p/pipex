/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jojeda-p <jojeda-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 12:39:26 by jojeda-p          #+#    #+#             */
/*   Updated: 2025/10/31 11:51:03 by jojeda-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static char	*find_path(char **envp)
{
	int	i;

	i = 0;
	while (envp[i])
	{
		if (envp[i][0] == 'P' && envp[i][1] == 'A' &&
			envp[i][2] == 'T' && envp[i][3] == 'H' &&
			envp[i][4] == '=')
			return (envp[i] + 5);
		i++;
	}
	return (NULL);
}

static char	*add_command(char **splitted_path, char *cmd)
{
	int		i;
	char	*path;
	char	*tmp;

	i = 0;
	while (splitted_path[i])
	{
		tmp = ft_strjoin(splitted_path[i], "/");
		path = ft_strjoin(tmp, cmd);
		free(tmp);
		if (access(path, X_OK) == 0)
			return (path);
		free(path);
		i++;
	}
	return (NULL);
}

char	*complete_path(char **envp, char *argv)
{
	char	*path;
	char	**splitted_path;
	char	*result;

	if (access (argv, X_OK) == 0)
		return (ft_strjoin(argv, ""));
	path = find_path(envp);
	if (!path)
		return (NULL);
	splitted_path = ft_split(path, ':');
	if (!splitted_path)
		return (NULL);
	result = add_command(splitted_path, argv);
	free_array(splitted_path);
	return (result);
}
