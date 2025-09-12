/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/22 12:58:27 by mboulagh          #+#    #+#             */
/*   Updated: 2025/09/12 18:03:01 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../mandatory/include/cub3d.h"

char	*ft_strrchr(char *str, int c)
{
	int		i;
	char	*s;

	s = (char *)str;
	i = (int)ft_strlen(str);
	while (i >= 0)
	{
		if (s[i] == (char)c)
			return ((char *)&s[i]);
		i--;
	}
	return (NULL);
}
