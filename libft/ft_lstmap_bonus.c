/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgremond <tgremond@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 14:16:17 by tgremond          #+#    #+#             */
/*   Updated: 2025/05/05 15:19:02 by tgremond         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*nn;
	t_list	*nl;
	void	*nc;

	nl = NULL;
	if (!lst || !f)
		return (NULL);
	while (lst)
	{
		nc = f(lst->content);
		nn = ft_lstnew(nc);
		if (!nc || !nn)
		{
			del(nc);
			ft_lstclear(&nl, del);
			return (NULL);
		}
		ft_lstadd_back(&nl, nn);
		lst = lst->next;
	}
	return (nl);
}
