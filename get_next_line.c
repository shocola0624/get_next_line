/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skotera <skotera@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 09:40:12 by skotera           #+#    #+#             */
/*   Updated: 2025/11/20 01:06:07 by skotera          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*ft_get_str(int fd, char *line, t_store *store)
{
	int		first;
	char	*buf;
	ssize_t	r;

	r = 1;
	first = 1;
	buf = (char *)malloc(BUFFER_SIZE * sizeof(char));
	if (!buf)
		return (NULL);
	while (r > 0)
	{
		r = read(fd, buf, BUFFER_SIZE);
		if (r == -1 || (first && r == 0 && *line == '\0'))
			return (free(buf), free(line), NULL);
		line = ft_joinbuf(line, buf, r, store);
		if (!line)
			return (free(buf), NULL);
		if (r < BUFFER_SIZE || buf[ft_printlen(buf, r) - 1] == '\n')
			break ;
		first = 0;
	}
	return (free(buf), line);
}

static char	*ft_storecpy(t_store *store)
{
	char	*new;
	ssize_t	i;
	ssize_t	len;

	i = 0;
	len = ft_printlen(store->store, store->s_len);
	new = (char *)malloc((len + 1) * sizeof(char));
	if (!new)
		return (NULL);
	while (i < BUFFER_SIZE)
	{
		if (i < len)
			new[i] = store->store[i];
		if (i + len < BUFFER_SIZE)
			store->store[i] = store->store[i + len];
		else
			store->store[i] = '\0';
		i++;
	}
	store->s_len -= len;
	new[len] = '\0';
	return (new);
}

char	*get_next_line(int fd)
{
	static t_store	store;
	char			*line;
	ssize_t			len;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	line = ft_storecpy(&store);
	len = ft_strlen(line);
	if (!line || (len > 0 && line[len - 1] == '\n'))
		return (line);
	line = ft_get_str(fd, line, &store);
	return (line);
}
