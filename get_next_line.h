/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skotera <skotera@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 15:48:13 by skotera           #+#    #+#             */
/*   Updated: 2025/10/28 09:35:36 by skotera          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <unistd.h>
# include <stdlib.h>

typedef struct	s_store{
	char	store[BUFFER_SIZE];
	int		s_len;
}	t_store;

char	*get_next_line(int fd);

char	*ft_joinbuf(char *line, char **buf, ssize_t r, t_store **store);

char	*ft_dup_realloc(char *line, ssize_t len, ssize_t print_len);

#endif