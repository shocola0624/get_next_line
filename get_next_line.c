/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skotera <skotera@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 09:40:12 by skotera           #+#    #+#             */
/*   Updated: 2025/10/31 21:06:35 by skotera          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	ft_fin(char *buf, ssize_t r)
{
	ssize_t	i;

	i = 0;
	while (i < r)
		if (buf[i++] == '\n')
			return (1);
	return (0);
}

static char	*ft_get_str(int fd, char **buf, char *line, t_store *store)
{
	ssize_t	i;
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
		if (r < BUFFER_SIZE || ft_fin(*buf, r))
		{
			store->s_len = ft_printlen(*buf, r);
			i = store->s_len;
			while (i < r)
			{
				store->store[i - (store->s_len)] = (*buf)[i];
				i++;
			}
			break ;
		}
	}
	return (line);
}

static char	*ft_storecpy(t_store *store)
{
	char	*new;
	ssize_t	i;
	ssize_t	len;

	i = 0;
	len = 0;
	while (len < store->s_len)
		if (store->store[len++] == '\n')
			break ;
	store->s_len -= len;
	new = (char *)malloc((len + 1) * sizeof(char));
	if (!new)
		return (NULL);
	while (i < len)
	{
		new[i] = store->store[i];
		if (i + len < BUFFER_SIZE)
			store->store[i] = store->store[i + len];
		else
			store->store[i] = '\0';
		i++;
	}
	new[i] = '\0';
	return (new);
}

char	*get_next_line(int fd)
{
	char			*buf;
	static t_store	store;
	char			*line;

	if (BUFFER_SIZE <= 0)
		return (NULL);
	buf = (char *)malloc(BUFFER_SIZE * sizeof(char));
	if (!buf)
		return (NULL);
	line = ft_storecpy(&store);
	if (!line || store.s_len > 0)
		return (free(buf), line);
	line = ft_get_str(fd, &buf, line, &store);
	return (free(buf), line);
}
