/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 22:12:11 by mboulagh          #+#    #+#             */
/*   Updated: 2025/09/12 18:03:04 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../mandatory/include/cub3d.h"

char	*read_line(int fd, char *temp)
{
	char	*buff;
	char	*join;
	int		reading;

	reading = 0;
	buff = ft_malloc((1) * sizeof(char) + 1);
	while (1)
	{
		reading = read(fd, buff, 1);
		if (reading < 0)
			return (NULL);
		if (reading == 0)
			break ;
		buff[reading] = '\0';
		join = ft_strjoin(temp, buff);
		temp = join;
		if (!temp)
			return (NULL);
		if (ft_strchr(buff, '\n'))
			break ;
	}
	return (temp);
}

char	*get(char *saved, int *k)
{
	size_t	i;
	size_t	j;
	char	*str;

	i = 0;
	j = 0;
	str = NULL;
	while (saved[i])
	{
		if (saved[i] == '\n')
		{
			i++;
			break ;
		}
		i++;
	}
	str = ft_malloc(sizeof(char) * (i + 1));
	if (!str)
		return (*k = i, NULL);
	while (j < i)
	{
		str[j] = saved[j];
		j++;
	}
	return (*k = i, str[j] = '\0', str);
}

char	*get_next_line(int fd)
{
	static char	*saved = 0;
	char		*line;
	char		*freeee;
	int			j;

	if (fd < 0)
		return (NULL);
	if (!saved)
		saved = ft_strdup("");
	saved = read_line(fd, saved);
	if (!saved)
		return (NULL);
	if (!saved[0])
		return (saved = NULL, NULL);
	line = get(saved, &j);
	if (!line || !line[0])
		return (saved = NULL, NULL);
	if (j == 0)
		return (saved = NULL, NULL);
	freeee = saved;
	saved = ft_strdup(&saved[j]);
	return (line);
}
