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

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

// includes

# include <stdlib.h>
# include <unistd.h>
# include <stddef.h>

// defines

# define READ_SIZE	10

// structures

typedef struct s_list
{
	char	*content;
	s_list	*next;
}				t_list;

// prototypes

char	*get_next_line(int fd);
void	ft_lstadd_back_new(t_list **lst, void *content);
void	ft_lstclear_no_del(t_list **lst);
void	bufloop(char *buf[READ_SIZE + 1], int *newline_bool, size_t *len, s_list **lst_line);
void	line_builder(t_list *lst_line, size_t len, char **line);
void	helper(int fd, char **stmp, int *stmp_bool, char **line);

#endif
