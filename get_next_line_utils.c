/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaravan <nsaravan@student.42ip>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 15:41:22 by nsaravan          #+#    #+#             */
/*   Updated: 2026/05/22 12:03:18 by nsaravan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *str)
{
	size_t	i;

	i = 0;
	if (!str)
		return (0);
	while (str[i])
		i++;
	return (i);
}

ssize_t	ft_find_nl(const char *str, size_t len)
{
	size_t	i;

	i = 0;
	if (!str)
		return (-1);
	while (i < len)
	{
		if (str[i] == '\n')
			return ((ssize_t)i);
		i++;
	}
	return (-1);
}

char	*ft_strdup_len(const char *str, size_t len)
{
	char	*dup;
	size_t	i;

	if (!str || len == 0)
		return (NULL);
	dup = malloc(len + 1);
	if (!dup)
		return (NULL);
	i = 0;
	while (i < len)
	{
		dup[i] = str[i];
		i++;
	}
	dup[i] = '\0';
	return (dup);
}

static int	ft_grow_line(t_line *line, size_t need)
{
	char	*new_str;
	size_t	i;
	size_t	new_cap;

	new_cap = line->cap;
	while (new_cap < need)
		new_cap = new_cap * 2;
	new_str = malloc(new_cap);
	if (!new_str)
		return (0);
	i = 0;
	while (i < line->len)
	{
		new_str[i] = line->str[i];
		i++;
	}
	new_str[i] = '\0';
	free(line->str);
	line->str = new_str;
	line->cap = new_cap;
	return (1);
}

int	ft_append(t_line *line, const char *src, size_t len)
{
	size_t	i;

	if (len == 0)
		return (1);
	if (line->len + len + 1 > line->cap)
	{
		if (!ft_grow_line(line, line->len + len + 1))
			return (0);
	}
	i = 0;
	while (i < len)
	{
		line->str[line->len + i] = src[i];
		i++;
	}
	line->len = line->len + len;
	line->str[line->len] = '\0';
	return (1);
}
