/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouvement.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mboulagh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 10:07:11 by mboulagh          #+#    #+#             */
/*   Updated: 2025/09/13 10:07:25 by mboulagh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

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
		&& d->map[(int)d->player_y / TILE][tx] != '1' && d->map[(int)d->player_y
		/ TILE][tx] != ' ' && d->map[ty][(int)d->player_x / TILE] != '1'
		&& d->map[ty][(int)d->player_x / TILE] != ' ')
	{
		d->player_x = nx;
		d->player_y = ny;
	}
	return (0);
}

int	key_rel(int key, t_vars *vars)
{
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

int	key_press(int key, t_vars *vars)
{
	if (key == 53)
		ft_close(vars);
	if (key == 13)
		vars->keys.w = 1;
	if (key == 1)
		vars->keys.a = 1;
	if (key == 2)
		vars->keys.s = 1;
	if (key == 0)
		vars->keys.d = 1;
	if (key == 123)
		vars->keys.right = 1;
	if (key == 124)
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
