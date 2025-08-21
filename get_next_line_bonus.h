/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bcosta-b <bcosta-b@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 00:01:18 by bcosta-b          #+#    #+#             */
/*   Updated: 2025/08/12 22:44:40 by bcosta-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1
# endif

# include <unistd.h>
# include <stdlib.h>

typedef struct s_read_ctx
{
	char	*buffer;
	ssize_t	bytes_read;
}	t_read_ctx;

typedef struct s_list
{
	struct s_node	*first;
	struct s_node	*last;
	size_t			count;
}	t_list;

typedef struct s_node
{
	int				id;
	int				is_complete;
	char			*tail;
	char			*tail_ptr;
	char			*end_line_pos;
	size_t			tail_len;
	size_t			next_line_len;
	struct s_node	*prev;
	struct s_node	*next;
	struct s_list	*list;
}	t_lst_node;

char		*get_next_line(int fd);
char		*ft_strchrnul(char *str, char c);
void		*ft_memcpy(void *dest, const void *src, size_t n);
void		*ft_calloc(size_t nmemb, size_t type_size);
char		*lst_delete(t_lst_node *node);
t_lst_node	*lst_add_first(t_list *lst, t_lst_node *node);

#endif