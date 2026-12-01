/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgirault <fgirault@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 10:03:59 by fgirault          #+#    #+#             */
/*   Updated: 2026/12/01 10:22:03 by fgirault         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HEADER_H
#define HEADER_H

// includes

#include <stdlib.h>
#include <unistd.h>
#include <stddef.h>

// defines

# define READ_SIZE	10

// structures

typedef struct	s_list
{
	char	*content;
	s_list	*next;
}				t_list;

// prototypes

char	*get_next_line(int fd);

#endif
