/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaravan <nsaravan@student.42ip>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 15:38:49 by nsaravan          #+#    #+#             */
/*   Updated: 2026/05/22 12:11:38 by nsaravan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	ft_save_rest(char **stash, t_line *line, char *src, size_t len)
{
	ssize_t	nl;
	size_t	rem;
	char	*new_stash;

	nl = ft_find_nl(src, len);
	if (nl < 0)
	{
		if (!ft_append(line, src, len))
			return (-1);
		return (0);
	}
	if (!ft_append(line, src, (size_t)nl + 1))
		return (-1);
	rem = len - ((size_t)nl + 1);
	new_stash = ft_strdup_len(src + nl + 1, rem);
	if (rem > 0 && !new_stash)
		return (-1);
	free(*stash);
	*stash = new_stash;
	return (1);
}

static int	ft_use_stash(char **stash, t_line *line)
{
	int		status;
	size_t	len;

	if (!*stash)
		return (0);
	len = ft_strlen(*stash);
	status = ft_save_rest(stash, line, *stash, len);
	if (status == 0)
	{
		free(*stash);
		*stash = NULL;
	}
	return (status);
}

static int	ft_read_to_line(int fd, char **stash, t_line *line)
{
	char	*buffer;
	ssize_t	bytes;
	int		status;

	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (-1);
	status = 0;
	bytes = 1;
	while (status == 0 && bytes > 0)
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes > 0)
			status = ft_save_rest(stash, line, buffer, (size_t)bytes);
	}
	free(buffer);
	if (bytes < 0)
		return (-1);
	return (status);
}

static int	ft_init_line(t_line *line)
{
	line->cap = 64;
	line->len = 0;
	line->str = malloc(line->cap);
	if (!line->str)
		return (0);
	line->str[0] = '\0';
	return (1);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	t_line		line;
	int			status;

	if (fd < 0 || BUFFER_SIZE <= 0 || read(fd, 0, 0) < 0)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	if (!ft_init_line(&line))
		return (NULL);
	status = ft_use_stash(&stash, &line);
	if (status == 0)
		status = ft_read_to_line(fd, &stash, &line);
	if (status < 0 || line.len == 0)
	{
		free(line.str);
		free(stash);
		stash = NULL;
		return (NULL);
	}
	return (line.str);
}
