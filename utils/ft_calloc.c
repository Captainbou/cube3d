/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/25 14:34:51 by mboulagh          #+#    #+#             */
/*   Updated: 2025/09/12 18:02:54 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../mandatory/include/cub3d.h"

void	*ft_calloc(size_t count, size_t size)
{
	char	*ptr;
	size_t	all;

	all = count * size;
	if (count && all / count != size)
		return (NULL);
	ptr = (char *)malloc(all);
	if (!ptr)
		return (NULL);
	ft_bzero(ptr, count * size);
	return ((void *)ptr);
}
