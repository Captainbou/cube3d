/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_help2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 18:38:33 by mboulagh          #+#    #+#             */
/*   Updated: 2025/08/29 18:14:20 by zbouchra         ###   ########.fr       */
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
				game->player_char = game->new_map_2d[y][x];
				game->player_y = (y * 32) + 16;
				game->player_x = (x * 32) + 16;
			}
			x++;
		}
		y++;
	}
game->init_angle = (double)(game->player_char == 'N')*(M_PI_2) 
							+ (double)(game->player_char == 'S')*(M_PI*3/2)
							+ (double)(game->player_char == 'E')*(0)       
							+ (double)(game->player_char == 'W')*(M_PI);  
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
