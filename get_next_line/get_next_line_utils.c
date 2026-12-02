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
	t_list	*tmp;
	t_list	*new;

	new = malloc(sizeof(t_list));
	if (new == 0)
		return ;
	new->content = content;
	new->next = 0;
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
		ft_lstadd_back_new(&flst, buf_tmp);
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

char	*gnu_strdup(char *dst, char *src, size_t *local_end_bool)
{
	size_t			l;

	l = 0;
	while (src[l] != '\n' || src[l] != '\0')
		l++;
	if (src[l] == '\0')
		*local_end_bool = 1;
	dst = malloc(sizeof(char) * (l + 1));
	l = 0;
	while (src[l] != '\0' || src[l] != '\n')
	{
		dst[l] = src[l];
		l++;
	}
	dst[l] = '\0';
	return (dst);
}

char	*helper(size_t l, char *file_str, char *line, size_t current_line)
{
	l = 0;
	while (l < current_line)
	{
		if (*file_str == '\n')
			l++;
		file_str++;
	}
	line = gnu_strdup(line, file_str, &l);
	return (line);
}
