/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgirault <fgirault@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 09:16:03 by fgirault          #+#    #+#             */
/*   Updated: 2026/11/16 09:26:15 by fgirault         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static void	first_iteration(t_list **const_newlst, t_list *newlst, int *test)
{
	if (*test == 0)
	{
		*const_newlst = newlst;
		*test = 1;
	}
}

static t_list	*helper(t_list **const_newlst, void (*del)(void *))
{
	ft_lstclear(const_newlst, del);
	return (0);
}

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*newlst;
	t_list	*const_newlst;
	t_list	*tmp;
	t_list	*lst_tmp;
	int		test;

	if (lst == 0 || f == 0 || del == 0)
		return (0);
	newlst = 0;
	test = 0;
	lst_tmp = lst;
	const_newlst = 0;
	while (lst_tmp != 0)
	{
		tmp = ft_lstnew(0);
		if (tmp == 0)
			return (helper(&const_newlst, del));
		tmp->content = f(lst_tmp->content);
		ft_lstadd_back(&newlst, tmp);
		first_iteration(&const_newlst, newlst, &test);
		lst_tmp = lst_tmp->next;
	}
	return (const_newlst);
}
