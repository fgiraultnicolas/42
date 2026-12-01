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

t_list	*ft_lstnew(void *content)
{
	t_list	*lst;

	lst = malloc(sizeof(t_list));
	if (lst == 0)
		return (0);
	lst->content = content;
	lst->next = 0;
	return (lst);
}

void	ft_lstadd_back(t_list **lst, t_list *new)
{
	t_list	*tmp;

	if (lst == 0 || new == 0)
		return ;
	if (*lst == 0)
	{
		*lst = new;
		new->next = 0;
		return ;
	}
	tmp = *lst;
	while (tmp->next != 0)
		tmp = tmp->next;
	tmp->next = new;
	new->next = 0;
	return ;
}

void	ft_strcat(char *dest, char *src)
{
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	while (dest[i] != '\0')
		i++;
	while (src[j] != '\0')
	{
		dest[i] = src[j];
		i++;
		j++;
	}
	dest[i] = '\0';
}

char	*file_to_str(int fd)
{
	char	buf_tmp[READ_SIZE];
	size_t	bytes_read;
	size_t	last_bytes_read;
	t_list	*flst;
	char	*str;

	bytes_read = 0;
	while (last_bytes_read != 0)
	{
		last_bytes_read = read(fd, buf_tmp, READ_SIZE);
		ft_lstadd_back(&flst, ft_lstnew(buf_tmp));
		bytes_read += last_bytes_read;
	}
	str = malloc(sizeof(char) * bytes_read);
	while (flst != 0)
	{
		ft_strcat(str, flst->content);
		flst = flst->next;
	}
	return (str);
}

char	*get_next_line(int fd)
{
	static size_t	current_line = 0;
	size_t			line_count;
	char			*l;

	current_line++;
	line_count = 0;
	l = file_to_str(fd);
	while (line_count < current_line)
	{

		line_count++;
	}
}
