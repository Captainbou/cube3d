/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouvement_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mboulagh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 16:38:29 by zbouchra          #+#    #+#             */
/*   Updated: 2025/09/13 09:05:34 by mboulagh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include_bonus/cub3d_bonus.h"

int	move_player(t_vars *d, double angle)
{
	double	nx;
	double	ny;
	int		tx;
	int		ty;

	nx = d->player_x + cos(angle) * SPEED;
	ny = d->player_y + sin(angle) * SPEED;
	if (cos(angle) > 0)
		tx = (int)((nx + 5) / TILE);
	else
		tx = (int)((nx - 5) / TILE);
	if (sin(angle) > 0)
		ty = (int)((ny + 5) / TILE);
	else
		ty = (int)((ny - 5) / TILE);
	if (tx > 0 && tx < d->game->x && ty > 0 && ty < d->game->y
		&& !ft_strchr("D 1", d->map[(int)d->player_y / TILE][tx])
		&& !ft_strchr("D 1", d->map[ty][(int)d->player_x / TILE]))
	{
		d->player_x = nx;
		d->player_y = ny;
	}
	return (0);
}

int	key_rel(int key, t_vars *vars)
{
	if (key == 49)
		vars->keys.space = 0;
	if (key == 13)
		vars->keys.w = 0;
	if (key == 1)
		vars->keys.a = 0;
	if (key == 2)
		vars->keys.s = 0;
	if (key == 0)
		vars->keys.d = 0;
	if (key == 123)
		vars->keys.right = 0;
	if (key == 124)
		vars->keys.left = 0;
	return (0);
}

void	break_wall(t_vars *game)
{
	double	dir_x;
	double	dir_y;
	int		dx;
	int		dy;

	dir_x = cos(game->agl_p);
	dir_y = sin(game->agl_p);
	if (game->map[(int)game->player_y / 32][(int)game->player_x / 32] == 'O')
		return ;
	dx = (int)(game->player_x + dir_x * 10);
	dy = (int)(game->player_y + dir_y * 10);
	if (dy / 32 < 0 || dx / 32 < 0)
		return ;
	if (game->map[dy / 32][dx / 32] == 'D')
		game->map[dy / 32][dx / 32] = 'O';
	else if (game->map[dy / 32][dx / 32] == 'O')
		game->map[dy / 32][dx / 32] = 'D';
}

int	key_press(int key, t_vars *vars)
{
	if (key == 53)
		ft_close(vars);
	else if (key == 14)
		break_wall(vars);
	else if (key == 49)
		vars->keys.space = 1;
	else if (key == 13)
		vars->keys.w = 1;
	else if (key == 1)
		vars->keys.a = 1;
	else if (key == 2)
		vars->keys.s = 1;
	else if (key == 0)
		vars->keys.d = 1;
	else if (key == 123)
		vars->keys.right = 1;
	else if (key == 124)
		vars->keys.left = 1;
	return (0);
}

int	ft_move_(t_vars *vars)
{
	if (vars->keys.w == 1)
		move_player(vars, vars->agl_p);
	if (vars->keys.a == 1)
		move_player(vars, vars->agl_p + M_PI);
	if (vars->keys.s == 1)
		move_player(vars, vars->agl_p + M_PI_2);
	if (vars->keys.d == 1)
		move_player(vars, vars->agl_p - M_PI_2);
	if (vars->keys.right == 1)
		vars->agl_p = normalize_angle(vars->agl_p - 0.03);
	if (vars->keys.left == 1)
		vars->agl_p = normalize_angle(vars->agl_p + 0.03);
	return (0);
}
