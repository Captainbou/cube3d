/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_data.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mboulagh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 10:07:36 by mboulagh          #+#    #+#             */
/*   Updated: 2025/09/13 10:08:12 by mboulagh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

double	distance_lenght(t_vars *data, t_cast r_vars)
{
	double	next_x;
	double	next_y;

	next_x = r_vars.x_intercept;
	next_y = r_vars.y_intercept;
	while ((int)(next_x / TILE) > 0 && (int)(next_x
			/ TILE) <= data->info_map.line_len && (int)(next_y / TILE) > 0
		&& (int)(next_y / TILE) <= data->info_map.num_lines
		&& (data->map[(int)(next_y / TILE)][(int)(next_x / TILE)] != '1'))
	{
		next_x += r_vars.x_step;
		next_y += r_vars.y_step;
	}
	return (sqrt((next_x - data->player_x) * (next_x - data->player_x) + (next_y
				- data->player_y) * (next_y - data->player_y)));
}

double	get_h_hit(t_vars *data, int index)
{
	t_cast	r_vars;

	if (fabs(sin(data->rays[index].angle)) < EPS)
		return (INFINITY);
	r_vars.y_intercept = floor(data->player_y / TILE) * TILE;
	if (sin(data->rays[index].angle) > 0)
	{
		r_vars.y_intercept += TILE;
		r_vars.y_step = TILE;
	}
	else
	{
		r_vars.y_intercept -= 0.0001;
		r_vars.y_step = -TILE;
	}
	r_vars.x_intercept = data->player_x + (r_vars.y_intercept - data->player_y)
		/ tan(data->rays[index].angle);
	r_vars.x_step = r_vars.y_step / tan(data->rays[index].angle);
	return (distance_lenght(data, r_vars));
}

double	get_v_hit(t_vars *data, int index)
{
	t_cast	r_vars;

	if (fabs(cos(data->rays[index].angle)) < EPS)
		return (INFINITY);
	r_vars.x_intercept = floor(data->player_x / TILE) * TILE;
	if (cos(data->rays[index].angle) > 0)
	{
		r_vars.x_intercept += TILE;
		r_vars.x_step = TILE;
	}
	else
	{
		r_vars.x_intercept -= 0.0001;
		r_vars.x_step = -TILE;
	}
	r_vars.y_intercept = data->player_y + (r_vars.x_intercept - data->player_x)
		* tan(data->rays[index].angle);
	r_vars.y_step = r_vars.x_step * tan(data->rays[index].angle);
	return (distance_lenght(data, r_vars));
}

void	get_ray_distance(t_vars *data, int index)
{
	double	hd;
	double	vd;

	hd = get_h_hit(data, index);
	vd = get_v_hit(data, index);
	if (hd < vd)
	{
		data->rays[index].distance = hd;
		data->rays[index].h_inter = 1;
	}
	else
	{
		data->rays[index].distance = vd;
		data->rays[index].h_inter = 0;
	}
}

int	get_der(t_vars *data, int i)
{
	if (data->rays[i].h_inter == 0)
	{
		if (data->rays[i].angle > M_PI_2 && data->rays[i].angle < 3 * M_PI_2)
			return (WEST);
		else
			return (EAST);
	}
	else if (data->rays[i].h_inter == 1)
	{
		if (data->rays[i].angle > 0 && data->rays[i].angle < M_PI)
			return (SOUTH);
		else
			return (NORTH);
	}
	return (0);
}
