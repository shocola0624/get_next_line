/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skotera <skotera@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 15:48:13 by skotera           #+#    #+#             */
/*   Updated: 2025/11/22 15:08:25 by skotera          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1000
# endif

# include <unistd.h>
# include <stdlib.h>

typedef struct s_store
{
	char	store[BUFFER_SIZE];
	int		s_len;
}	t_store;

char	*get_next_line(int fd);

ssize_t	ft_strlen(char *s);

ssize_t	ft_printlen(char *buf, ssize_t r);

char	*ft_joinbuf(char *line, char *buf, ssize_t r, t_store *store);

#endif