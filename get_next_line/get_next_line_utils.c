/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgirault <fgirault@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 16:03:09 by fgirault          #+#    #+#             */
/*   Updated: 2026/12/02 16:03:20 by fgirault         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	ft_lstadd_back_new(t_list **lst, void *content)
{
	t_list	*newlst;
	t_list	*tmp;

	newlst = malloc(sizeof(t_list));
	if (newlst == 0)
		return ;
	newlst->content = content;
	newlst->next = 0;
	if (*lst == 0)
	{
		*lst = newlst;
		return ;
	}
	tmp = *lst;
	while (tmp->next != 0)
		tmp = tmp->next;
	tmp->next = newlst;
	return ;
}

void	ft_lstclear_no_del(t_list **lst)
{
	t_list	*tmp1;
	t_list	*tmp2;

	if (lst == 0)
		return ;
	tmp1 = *lst;
	*lst = 0;
	while (tmp1 != 0)
	{
		tmp2 = tmp1->next;
		free(tmp1);
		tmp1 = tmp2;
	}
}

void	bufloop(char *buf[READ_SIZE+ 1], int *newline_bool, size_t *len, s_list **lst_line)
{
	size_t	i;
	size_t	j;
	char	tmp[READ_SIZE + 1];

	i = 0;
	while (*buf[i] != '\0' && *newline_bool != 1)
	{
		*len++;
		tmp[i] = *buf[i];
		if (*buf[i] == '\n')
		{
			j = 0;
			while (*buf[i + 1] != '\0')
			{
				i++;
				stmp[j] = *buf[i];
				j++;
			}
			stmp[j + 1] = '\0';
			*newline_bool = 1;
			stmp_bool = 1;
		}
		i++;
	}
	tmp[i] = '\0';
	ft_lstadd_back_new(lst_line, &tmp);
}

void	line_builder(t_list *lst_line, size_t len, char **line)
{
	size_t	i;
	size_t	j;
	t_list	*lst_tmp;

	j = 0;
	lst_tmp = lst_line;
	*line = malloc(sizeof(char) * (len + 1));
	while (lst_tmp->next != 0)
	{
		i = 0;
		while (lst_tmp->content[i] != '\0')
		{
			*line[j] = lst_tmp->content[i];
			i++;
			j++;
		}
		lst_tmp = lst_tmp->next;
	}
	ft_lstclear_no_del(&lst_line);
	*line[j] = '\0';
}

void	helper(int fd, char **stmp, int *stmp_bool, char **line)
{
	char buf[READ_SIZE + 1];
	int newline_bool;
	t_list	*lst_line;
	size_t	len;
	size_t	bytes_read;

	endfile = 0;
	len = 0;
	newline_bool = 0;
	bytes_read = 0;
	if (*stmp_bool == 1)
		bufloop(stmp, &newline_bool, &len, &lst_line);
	*stmp_bool = 0;
	while (newline_bool == 0)
	{
		bytes_read = read(fd, buf, READ_SIZE);
		buf[bytes_read] = '\0';
		bufloop(&buf, &newline_bool, &len, &lst_line);
		if (bytes_read <= READ_SIZE);
		{
			newline_bool = 1;
			if (bytes_read == 0)
			{
				free(*line);
				return (0);
			}
		}
	}
	line_builder(lst_line, len, line);
}
