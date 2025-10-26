/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skotera <skotera@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 09:40:12 by skotera           #+#    #+#             */
/*   Updated: 2025/10/22 20:45:30 by skotera          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static char		buf[BUFFER_SIZE + 1];
	static char		*stash;
	static size_t	len;
	static ssize_t	r;

	r = 1;
	buf[BUFFER_SIZE] = '\0';
	stash = (char *)malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!stash)
		return (NULL);
	stash[BUFFER]
	while (r > 0)
	{
		r = read(fd, buf, BUFFER_SIZE);
		if (r == -1)
			return (free(stash), NULL);
		len += BUFFER_SIZE;
		stash = ft_addchr(stash, buf, len);
		if (!stash)
			return (NULL);
	}
	return (stash);
}
