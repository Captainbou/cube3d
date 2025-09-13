/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_help2_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 18:38:33 by mboulagh          #+#    #+#             */
/*   Updated: 2025/09/13 11:16:07 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include_bonus/cub3d_bonus.h"

int	is_wall_limit(t_game *game, int player)
{
	int	y;
	int	x;

	if (player != 1)
		puts_error("only one player \nOr empty file");
	y = 1;
	while (y < game->y + 1)
	{
		x = 1;
		while (x < game->x + 1)
		{
			if (game->new_map_2d[y][x] == '0' || game->new_map_2d[y][x] == 'D'
				|| ft_strchr(IS_PLAYER, game->new_map_2d[y][x])
				|| game->new_map_2d[y][x] == game->player)
			{
				if (game->new_map_2d[y - 1][x] == ' ' || game->new_map_2d[y
					+ 1][x] == ' ' || game->new_map_2d[y][x - 1] == ' '
					|| game->new_map_2d[y][x + 1] == ' ')
					puts_error("The map must be closed/surrounded by walls");
			}
			x++;
		}
		y++;
	}
	return (0);
}

int	init_player_angl(t_game *game, int player)
{
	game->init_angle = (double)(game->player_char == 'N') * (M_PI * 3.0 / 2.0)
		+ (double)(game->player_char == 'S') * (M_PI_2)
		+ (double)(game->player_char == 'E') * 0.0
		+ (double)(game->player_char == 'W') * M_PI;
	return (is_wall_limit(game, player));
}

int	valid_map_char(t_game *game)
{
	int	player;
	int	y;
	int	x;

	player = 0;
	y = 1;
	while (y < game->y + 1)
	{
		x = 1;
		while (x < game->x + 1)
		{
			if (!ft_strchr(MAP_C, game->new_map_2d[y][x])
				|| (ft_strchr(IS_PLAYER, game->new_map_2d[y][x]) && player > 1))
				puts_error("The map must be composed of only valid caracter");
			if (ft_strchr(IS_PLAYER, game->new_map_2d[y][x++]))
			{
				player++;
				game->player_char = game->new_map_2d[y][x - 1];
				game->player_y = (y * 32) + 16;
				game->player_x = ((x - 1) * 32) + 16;
			}
		}
		y++;
	}
	return (init_player_angl(game, player));
}
