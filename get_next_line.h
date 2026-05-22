/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaravan <nsaravan@student.42ip>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 15:43:42 by nsaravan          #+#    #+#             */
/*   Updated: 2026/05/22 12:01:16 by nsaravan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

typedef struct s_line
{
	char	*str;
	size_t	len;
	size_t	cap;
}	t_line;

char	*get_next_line(int fd);
size_t	ft_strlen(const char *str);
ssize_t	ft_find_nl(const char *str, size_t len);
char	*ft_strdup_len(const char *str, size_t len);
int		ft_append(t_line *line, const char *src, size_t len);

#endif
