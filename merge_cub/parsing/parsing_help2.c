/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_help2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mboulagh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 18:38:33 by mboulagh          #+#    #+#             */
/*   Updated: 2025/08/20 18:51:34 by mboulagh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

int	is_wall_limit(t_game *game, int player)
{
	int	y;
	int	x;

	if (player != 1)
		puts_error(4111);
	y = 1;
	while (y < game->y + 1)
	{
		x = 1;
		while (x < game->x + 1)
		{
			if (game->new_map_2d[y][x] == '0'
				|| game->new_map_2d[y][x] == game->player)
			{
				if (game->new_map_2d[y - 1][x] == ' '
					|| game->new_map_2d[y + 1][x] == ' '
					|| game->new_map_2d[y][x - 1] == ' '
					|| game->new_map_2d[y][x + 1] == ' ')
					puts_error(40000);
			}
			x++;
		}
		y++;
	}
	return (0);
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
			if (!strchr(MAP_C, game->new_map_2d[y][x])
				|| (strchr(IS_PLAYER, game->new_map_2d[y][x])
				&& player > 1))
				puts_error(30);
			if (strchr(IS_PLAYER, game->new_map_2d[y][x]))
			{
				player++;
				game->player_y = y;
				game->player_x = x;
			}
			x++;
		}
		y++;
	}
	return (is_wall_limit(game, player));
}

void	print_grid(char **grid)
{
	int	i;

	if (!grid)
		return ;
	i = 0;
	while (grid[i])
	{
		printf("%s\n", grid[i]);
		i++;
	}
}
