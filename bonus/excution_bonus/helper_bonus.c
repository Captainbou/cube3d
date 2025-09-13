/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helper_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 11:01:30 by zbouchra          #+#    #+#             */
/*   Updated: 2025/09/13 11:14:02 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include_bonus/cub3d_bonus.h"

void	draw_floor_cieling(t_vars *data)
{
	int	i;
	int	j;

	i = 0;
	while (i < HEIGHT / 2)
	{
		j = 0;
		while (j < WIDTH)
		{
			put_pixel_to_image(j, i, data->game->ceiling_c, data);
			j++;
		}
		i++;
	}
	while (i < HEIGHT)
	{
		j = 0;
		while (j < WIDTH)
		{
			put_pixel_to_image(j, i, data->game->floor_c, data);
			j++;
		}
		i++;
	}
}

int	draw_animation(t_vars *data)
{
	static int	frame;
	static int	tick;
	static int	viseted;

	if (data->keys.space == 1 && !viseted)
		viseted = 1;
	if (viseted == 1)
	{
		if (++tick > 3)
		{
			tick = 0;
			frame++;
			if (frame > 4)
			{
				viseted = 0;
				frame = 0;
			}
		}
	}
	else if (frame == 4)
	{
		frame = 0;
		tick = 0;
	}
	return (frame);
}

void	draw_minimap_helper(t_vars *data, int y)
{
	if (data->mmap.x <= ((5 * 32) / 2) + 5 && data->mmap.x >= ((5 * 32) / 2) - 5
		&& (y <= ((5 * 32) / 2) + 5 && y >= ((5 * 32) / 2) - 5))
		put_pixel_to_image(data->mmap.x, y, 0xFF0000, data);
	else if (data->map[data->mmap.y_map]
		&& data->map[data->mmap.y_map][data->mmap.x_map] == '1')
		put_pixel_to_image(data->mmap.x, y, 0, data);
	else if (data->map[data->mmap.y_map]
		&& data->map[data->mmap.y_map][data->mmap.x_map] == 'D')
		put_pixel_to_image(data->mmap.x, y, 0x00FF00, data);
	else if (data->map[data->mmap.y_map]
		&& data->map[data->mmap.y_map][data->mmap.x_map] == 'O')
		put_pixel_to_image(data->mmap.x, y, 0x0000FF, data);
	else
		put_pixel_to_image(data->mmap.x, y, 0xFFFFFF, data);
}

void	draw_minimap(t_vars *data, double st_x, double st_y, int y)
{
	while (y < (5 * 32))
	{
		data->mmap.x = 0;
		data->mmap.cur_map_x = st_x;
		while (data->mmap.x < (5 * 32))
		{
			data->mmap.x_map = (int)(data->mmap.cur_map_x / 32);
			data->mmap.y_map = (int)(st_y / 32);
			draw_minimap_helper(data, y);
			data->mmap.cur_map_x++;
			data->mmap.x++;
		}
		st_y++;
		y++;
	}
}

int	mouse_mouvement(int x, int y, t_vars *data)
{
	static int	f;

	(void)y;
	if (x == data->mouse_pos && f == 0)
		data->agl_p += 0.04;
	else if (x == data->mouse_pos && f == 1)
		data->agl_p -= 0.04;
	if (x > data->mouse_pos)
		data->agl_p += 0.04;
	else if (x < data->mouse_pos)
		data->agl_p -= 0.04;
	data->mouse_pos = x;
	if (x > WIDTH / 2)
		f = 0;
	else
		f = 1;
	return (0);
}
