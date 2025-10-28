/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skotera <skotera@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 09:40:12 by skotera           #+#    #+#             */
/*   Updated: 2025/10/28 09:35:07 by skotera          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	ft_fin(char *buf)
{
	int	i;

	while (buf[i])
		if (buf[i++] == '\n')
			return (1);
	return (0);
}

static char	*ft_get_str(int fd, char **buf, char *line, t_store **store)
{
	ssize_t	r;

	r = 1;
	while (r > 0)
	{
		r = read(fd, *buf, BUFFER_SIZE);
		if (r == -1)
			return (free(line), NULL);
		line = ft_joinbuf(line, buf, r, store);
		if (!line)
			return (NULL);
		if (r < BUFFER_SIZE || ft_fin(buf))
		{
			
			break ;
		}
	}
	return (line);
}

char	*get_next_line(int fd)
{
	char			buf[BUFFER_SIZE];
	static t_store	*store;
	char			*line;

	if (BUFFER_SIZE <= 0)
		return (NULL);
	line = ft_dup_realloc(store->store, store->s_len, 1);
	if (!line)
		return (NULL);
	line[store->s_len] = '\0';
	line = ft_get_str(fd, &buf, line, &store);
	return (line);
}
