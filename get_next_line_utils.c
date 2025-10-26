/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skotera <skotera@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 18:40:07 by skotera           #+#    #+#             */
/*   Updated: 2025/10/26 16:48:29 by skotera          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static ssize_t	ft_printlen(char *buf, ssize_t r)
{
	ssize_t	buf_len;

	buf_len = 0;
	while (buf_len < r)
		if (buf[buf_len++] == '\n')
			break ;
	return (buf_len);
}

static char	*ft_realloc(char *line, ssize_t len, ssize_t print_len)
{
	char	*new;
	ssize_t	i;

	i = 0;
	new = (char *)malloc((len + print_len + 1) * sizeof(char));
	if (!new)
		return (free(line), NULL);
	while (i < len)
	{
		new[i] = line[i];
		i++;
	}
	return (free(line), new);
}

char	*ft_joinbuf(char *line, char *buf, ssize_t r)
{
	ssize_t			i;
	ssize_t			print_len;
	static ssize_t	len;
	char			*new;

	i = 0;
	print_len = ft_printlen(buf, r);
	new = ft_realloc(line, len, print_len);
	if (!new)
		return (NULL);
	len += print_len;
	while (i < len - print_len)
	{
		new[i] = line[i];
		i++;
	}
	free(line);
	while (i < len)
	{
		new[i] = buf[i + print_len - len];
		i++;
	}
	new[i] = '\0';
	return (new);
}
