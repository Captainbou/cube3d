/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mboulagh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 18:30:01 by mboulagh          #+#    #+#             */
/*   Updated: 2025/08/19 19:23:23 by mboulagh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

int	puts_error(int flag_exit)
{
	printf("error%d\n", flag_exit);
	if (flag_exit != 0)
	{
		exit(1);
		return (0);
	}
	return (0);
}

void	tab_to_space(char *buff)
{
	int	i;

	i = 0;
	while (buff[i])
	{
		if (buff[i] == '\t')
			buff[i] = ' ';
		i++;
	}
}

int	ac_split(char **av)
{
	int	i;

	i = 0;
	while (av && av[i])
		i++;
	return (i);
}

int	is_emty(char *str)
{
	int	i;

	i = 0;
	while (str[i] && str[i] == ' ')
		i++;
	if (str[i] == '\n')
		i++;
	return (i == ft_strlen(str));
}

int	is_arg(char *arg, t_game *game)
{
	if (!arg)
		return (-1);
	if (!ft_strncmp(arg, "NO", 3))
		return (1);
	else if (!ft_strncmp(arg, "SO", 3))
		return (2);
	else if (!ft_strncmp(arg, "WE", 3))
		return (3);
	else if (!ft_strncmp(arg, "EA", 3))
		return (4);
	else if (!ft_strncmp(arg, "F", 2))
		return (5);
	else if (!ft_strncmp(arg, "C", 2))
		return (6);
	if (game->path == 0)
		return (-1);
	return (0);
}
