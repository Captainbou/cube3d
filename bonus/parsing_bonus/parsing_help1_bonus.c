/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_help1_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mboulagh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 18:36:49 by mboulagh          #+#    #+#             */
/*   Updated: 2025/09/13 10:01:57 by mboulagh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include_bonus/cub3d_bonus.h"

int	hundle_texture_file(t_game *game, int arg)
{
	game->buff_2d = ft_split(game->buff, ' ');
	if (ac_split(game->buff_2d) != 2 && !(game->path == 0 && game->f_c == 0))
		puts_error("only one of WE , NO , SO , WE ||  F , C \n \
		OR only one argument");
	game->file = game->buff_2d[1];
	game->buff_2d[0] = ft_strncpy(game->buff_2d[0], game->buff, 2);
	arg = is_arg(game->buff_2d[0], game);
	if (arg == NO && !game->fds[NO])
		game->path--;
	else if (arg == SO && !game->fds[SO])
		game->path--;
	else if (arg == WE && !game->fds[WE])
		game->path--;
	else if (arg == EA && !game->fds[EA])
		game->path--;
	else
		puts_error("Argument start with [NO],[SO],[WE],[EA] or [F],[C]sss \n");
	if (!is_valid_ext(game, "xpm", arg))
		puts_error("wall texture in format *.xpm");
	return (0);
}

void	help_color(t_game *game, int arg, char **args)
{
	int	i;

	if (arg == F)
	{
		game->floor[0] = ft_atoi(args[0]);
		game->floor[1] = ft_atoi(args[1]);
		game->floor[2] = ft_atoi(args[2]);
		game->floor_c = (game->floor[0] << 16)
			| (game->floor[1] << 8) | (game->floor[2]);
	}
	else if (arg == C)
	{
		game->color[0] = ft_atoi(args[0]);
		game->color[1] = ft_atoi(args[1]);
		game->color[2] = ft_atoi(args[2]);
		game->ceiling_c = (game->color[0] << 16)
			| (game->color[1] << 8) | (game->color[2]);
	}
	i = 0;
	while (i++ < 3)
	{
		if ((arg == C && game->color[i - 1] > 255) || (arg == F && game->floor[i
					- 1] > 255))
			puts_error("R,G,B colors in range color [0,255]");
	}
}

int	is_valid_color(t_game *game, int arg)
{
	int		i;
	int		cm;
	char	**args;

	i = 0;
	cm = 0;
	while (game->buff_2d[1][i])
	{
		if (!ft_strchr(",0123456789 \n", game->buff_2d[1][i]))
			puts_error("R,G,B colors only number");
		if (game->buff_2d[1][i] == ',')
			cm++;
		i++;
	}
	args = ft_split(game->buff_2d[1], ',');
	i = 0;
	while (args && args[i])
	{
		if (is_emty(args[i++]) || ac_split(args) != 3)
			puts_error("only 3 number and 2 \',\'");
	}
	if (cm != 2)
		puts_error("only 3 number and 2 \',\'");
	help_color(game, arg, args);
	return (0);
}

void	get_max_len(t_game *game)
{
	int	max;
	int	len;
	int	i;

	game->map_2d = ft_split(game->map_1d, '\n');
	if (!game->map_2d)
		return ;
	max = 0;
	i = 0;
	while (game->map_2d[i])
	{
		len = ft_strlen(game->map_2d[i]);
		if (len > max)
			max = len;
		i++;
	}
	game->x = max;
	game->y = ac_split(game->map_2d);
}

int	get_new_map(t_game *game)
{
	int	i;
	int	j;

	i = 0;
	game->new_map_2d = malloc((game->y + 3) * sizeof(char *));
	if (!game->new_map_2d)
		puts_error("malloc failed");
	while (i < game->y + 2)
	{
		game->new_map_2d[i] = ft_calloc(game->x + 3, 1);
		if (!game->new_map_2d[i])
		{
			while (--i >= 0)
				free(game->new_map_2d[i]);
			return (free(game->new_map_2d), puts_error("malloc failed"));
		}
		ft_memset(game->new_map_2d[i++], ' ', game->x + 2);
	}
	game->new_map_2d[i] = NULL;
	i = 0;
	j = 1;
	while (game->map_2d && game->map_2d[i])
	{
		ft_memcpy(game->new_map_2d[j] + 1, game->map_2d[i],
			ft_strlen(game->map_2d[i]));
		i++;
		j++;
	}
	return (0);
}
