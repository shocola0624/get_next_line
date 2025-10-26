/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skotera <skotera@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 09:40:12 by skotera           #+#    #+#             */
/*   Updated: 2025/10/26 16:36:08 by skotera          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	char		buf[BUFFER_SIZE];
	static char	*line;
	ssize_t		r;
	int			flag;

	r = 1;
	flag = 1;
	while (r > 0)
	{
		r = read(fd, buf, BUFFER_SIZE);
		if (r == -1 || (r == 0 && flag))
			return (free(line), NULL);
		flag = 0;
		line = ft_joinbuf(line, buf, r);
		if (!line)
			return (NULL);
	}
	return (line);
}
