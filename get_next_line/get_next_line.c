/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgirault <fgirault@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 10:04:05 by fgirault          #+#    #+#             */
/*   Updated: 2026/12/01 14:04:42 by fgirault         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static size_t	current_line = 0;
	static size_t	end_bool = 0;
	size_t			l;
	char			*file_str;
	char			*line;

	current_line++;
	file_str = file_to_str(fd);
	l = 0;
	if (end_bool == 1)
		return (0);
	if (current_line == 1)
		line = gnu_strdup(line, file_str, &l);
	else
		line = helper(l, file_str, line, current_line);
	end_bool = l;
	current_line++;
	return (line);
}
