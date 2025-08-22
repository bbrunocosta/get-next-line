/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bcosta-b <bcosta-b@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 00:01:13 by bcosta-b          #+#    #+#             */
/*   Updated: 2025/08/24 15:41:01 by bcosta-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static t_lst_node	*lst_get_or_add_by_fd(t_list *lst, int fd)
{
	t_lst_node	*node;

	if (!lst)
		return (NULL);
	node = lst->first;
	while (node)
	{
		if (node->id == fd)
			return (node);
		node = node->next;
	}
	node = ft_calloc(1, sizeof(t_lst_node));
	if (!node)
		return (NULL);
	node->id = fd;
	return (lst_add_first(lst, node));
}

static char	*join_content(char *s1, size_t s1_len, char *s2, size_t s2_len)
{
	char	*dest;

	dest = ft_calloc(s1_len + s2_len + 1, sizeof(char));
	if (!dest)
		return (NULL);
	if (s1)
		ft_memcpy(dest, s1, s1_len);
	if (s2)
		ft_memcpy(dest + s1_len, s2, s2_len);
	dest[s1_len + s2_len] = '\0';
	return (dest);
}

static char	*get_first_line_or_null(t_lst_node *node)
{
	char	*line;

	if (!node->tail || !node->end_line_pos)
		return (lst_delete(node));
	line = ft_calloc(node->next_line_len + 1, sizeof(char));
	if (!line)
		return (lst_delete(node));
	ft_memcpy(line, node->tail, node->next_line_len);
	if (!*node->end_line_pos || !*(node->end_line_pos + 1))
		lst_delete(node);
	else
	{
		node->tail += node->next_line_len;
		node->tail_len -= node->next_line_len;
		node->end_line_pos = ft_strchrnul(node->tail, '\n');
		node->is_complete = *node->end_line_pos == '\n';
		node->next_line_len = node->end_line_pos
			- node->tail + node->is_complete;
	}
	return (line);
}

static char	*get_line_from_file(t_lst_node *n, int fd)
{
	t_read_ctx	c;

	c.bytes_read = 0;
	c.buffer = ft_calloc(BUFFER_SIZE + 1, sizeof(char));
	while (c.buffer && !n->is_complete)
	{
		c.bytes_read = read(fd, c.buffer, BUFFER_SIZE);
		if (c.bytes_read == 0 || c.bytes_read == (ssize_t) - 1)
			break ;
		n->tail = join_content(n->tail,
				n->tail_len, c.buffer, c.bytes_read);
		if (!n->tail)
			return (free(c.buffer), lst_delete(n));
		n->tail_len += c.bytes_read;
		n->end_line_pos = ft_strchrnul(n->tail, '\n');
		n->is_complete = (*n->end_line_pos == '\n');
		free(n->tail_ptr);
		n->tail_ptr = n->tail;
		n->next_line_len = (size_t)(n->end_line_pos
				- n->tail_ptr) + (size_t)n->is_complete;
	}
	free(c.buffer);
	if (!c.buffer || c.bytes_read == (ssize_t)-1)
		return (lst_delete(n));
	return (get_first_line_or_null(n));
}

char	*get_next_line(int fd)
{
	static t_list	lst;
	t_lst_node		*node;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	node = lst_get_or_add_by_fd(&lst, fd);
	if (!node)
		return (NULL);
	if (node->is_complete)
		return (get_first_line_or_null(node));
	return (get_line_from_file(node, fd));
}
