/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bcosta-b <bcosta-b@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 00:01:29 by bcosta-b          #+#    #+#             */
/*   Updated: 2025/08/12 22:44:29 by bcosta-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*ft_strchrnul(char *str, char c)
{
	while (str && *str && *str != c)
		str++;
	return (str);
}

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	unsigned char		*d;
	const unsigned char	*s;

	if (dest == src || n == 0)
		return (dest);
	d = (unsigned char *)dest;
	s = (const unsigned char *)src;
	while (n--)
		*d++ = *s++;
	return (dest);
}

void	*ft_calloc(size_t nmemb, size_t type_size)
{
	void			*ptr;
	unsigned char	*p;
	size_t			size;

	size = nmemb * type_size;
	if (size != 0 && nmemb > (size_t) -1 / type_size)
		return (NULL);
	ptr = malloc(size);
	if (!ptr)
		return (NULL);
	p = ptr;
	while (size--)
		*p++ = 0;
	return (ptr);
}

char	*lst_delete(t_lst_node *node)
{
	if (node->prev)
		node->prev->next = node->next;
	else
		node->list->first = node->next;
	if (node->next)
		node->next->prev = node->prev;
	else
		node->list->last = node->prev;
	if (node->list->count > 0)
		node->list->count--;
	free(node->tail_ptr);
	free(node);
	return (NULL);
}

t_lst_node	*lst_add_first(t_list *lst, t_lst_node *node)
{
	if (!lst || !node)
		return (NULL);
	node->list = lst;
	node->prev = NULL;
	if (lst->count)
	{
		lst->first->prev = node;
		node->next = lst->first;
	}
	else
	{
		node->next = NULL;
		lst->last = node;
	}
	lst->first = node;
	lst->count++;
	return (node);
}
