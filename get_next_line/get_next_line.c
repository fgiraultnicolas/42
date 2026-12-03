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
	static char	stmp[READ_SIZE + 1];
	static int	stmp_bool = 0;
	char	*sstmp;
	int	sstmp_bool;
	char	*line;

	sstmp = stmp;
	sstmp_bool = stmp_bool;
	helper(fd, &sstmp, &sstmp_bool, &line);
	stmp = sstmp;
	stmp_bool = sstmp_bool;
	return (line);
}
