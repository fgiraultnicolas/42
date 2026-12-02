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
char	*helper(size_t l, char *file_str, char *line, size_t current_line);
char	*gnu_strdup(char *dst, char *src, size_t *local_end_bool);
char	*file_to_str(int fd);
void	ft_strcat(char *dest, char *src);
void	ft_lstadd_back_new(t_list **lst, void *content);

#endif
