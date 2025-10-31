/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skotera <skotera@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 18:40:07 by skotera           #+#    #+#             */
/*   Updated: 2025/10/31 20:39:35 by skotera          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static ssize_t	ft_strlen(char *s)
{
	ssize_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

ssize_t	ft_printlen(char *buf, ssize_t r)
{
	ssize_t	print_len;

	print_len = 0;
	while (print_len < r)
		if (buf[print_len++] == '\n')
			break ;
	return (print_len);
}

static char	*ft_dup_realloc(char *line, ssize_t len, ssize_t print_len)
{
	char	*new;
	ssize_t	i;

	i = 0;
	new = (char *)malloc((len + print_len + 1) * sizeof(char));
	if (!new)
		return (NULL);
	while (i < len)
	{
		new[i] = line[i];
		i++;
	}
	new[i] = '\0';
	return (new);
}

char	*ft_joinbuf(char *line, char **buf, ssize_t r, t_store *store)
{
	ssize_t	i;
	ssize_t	print_len;
	ssize_t	len;
	char	*new;

	i = 0;
	len = ft_strlen(line);
	print_len = ft_printlen(*buf, r);
	new = ft_dup_realloc(line, len, print_len);
	if (!new)
		return (free(line), NULL);
	while (i < print_len)
	{
		new[i + len] = (*buf)[i];
		i++;
	}
	new[i + len] = '\0';
	while (i < r)
	{
		(store)->store[i - print_len] = (*buf)[i];
		i++;
	}
	(store)->s_len = r - print_len;
	len += print_len;
	return (free(line), new);
}
