/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub_bonus.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 16:38:19 by zbouchra          #+#    #+#             */
/*   Updated: 2025/09/13 11:13:39 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include_bonus/cub3d_bonus.h"

void	draw_tex_help(t_vars *data, int i)
{
	data->rays[i].dir = get_der(data, i);
	data->img_text = &data->img_arr[data->rays[i].dir];
	if (data->rays[i].is_door_h == 1 || data->rays[i].is_door_v == 1)
		data->img_text = &data->img_arr[4];
	data->t_inf.hit_x = data->player_x + data->rays[i].distance
		* cos(data->rays[i].angle);
	data->t_inf.hit_y = data->player_y + data->rays[i].distance
		* sin(data->rays[i].angle);
}

void	draw_texture(t_vars *data, int i)
{
	int		y;
	char	*pos;

	draw_tex_help(data, i);
	if (data->rays[i].dir == EAST || data->rays[i].dir == WEST)
		data->t_inf.wall_x = fmod(data->t_inf.hit_y, TILE) / TILE;
	else
		data->t_inf.wall_x = fmod(data->t_inf.hit_x, TILE) / TILE;
	data->t_inf.tex_x = (int)(data->t_inf.wall_x * data->img_text->w);
	data->t_inf.step_tex = (data->img_text->h) / data->t_inf.wallheight;
	data->t_inf.data_text_pos = (data->t_inf.walltop - (HEIGHT) / 2
			+ data->t_inf.wallheight / 2) * data->t_inf.step_tex;
	y = data->t_inf.walltop;
	while (y < data->t_inf.wallbot)
	{
		data->t_inf.tex_y = (int)data->t_inf.data_text_pos;
		data->t_inf.data_text_pos += data->t_inf.step_tex;
		pos = data->img_text->img_ptr + (data->t_inf.tex_y
				* data->img_text->size_len) + (data->t_inf.tex_x
				* (data->img_text->bits_per_pixel / 8));
		data->t_inf.color = *(unsigned int *)pos;
		put_pixel_to_image(i, y++, data->t_inf.color, data);
	}
}

void	put_fov(t_vars *data)
{
	int	i;

	i = 0;
	data->t_inf.start = data->agl_p - data->t_inf.fov / 2;
	while (i < WIDTH)
	{
		data->rays[i].is_door_h = 0;
		data->rays[i].is_door_v = 0;
		data->rays[i].angle = normalize_angle(data->t_inf.start + i
				* data->t_inf.step);
		get_ray_distance(data, i);
		data->t_inf.real_dist = data->rays[i].distance * cos(data->rays[i].angle
				- data->agl_p);
		data->t_inf.projplane = (WIDTH) / (2 * tan(data->t_inf.fov / 2));
		data->t_inf.wallheight = (TILE / data->t_inf.real_dist)
			* data->t_inf.projplane;
		data->t_inf.wallhstrip = (int)data->t_inf.wallheight;
		data->t_inf.walltop = ((HEIGHT) / 2) - data->t_inf.wallhstrip / 2;
		if (data->t_inf.walltop < 0)
			data->t_inf.walltop = 0;
		data->t_inf.wallbot = ((HEIGHT) / 2) + data->t_inf.wallhstrip / 2;
		if (data->t_inf.wallbot > HEIGHT)
			data->t_inf.wallbot = HEIGHT;
		draw_texture(data, i++);
	}
}

int	hook(t_vars *data)
{
	int	frame;

	draw_floor_cieling(data);
	ft_move_(data);
	put_fov(data);
	draw_minimap(data, data->player_x - (2.5 * 32), data->player_y - (2.5 * 32),
		0);
	mlx_put_image_to_window(data->mlx, data->win, data->img.img, 0, 0);
	frame = draw_animation(data);
	mlx_put_image_to_window(data->mlx, data->win, data->an_arr[frame].img,
		(WIDTH / 2) - (data->an_arr[frame].w / 2), HEIGHT
		- data->an_arr[frame].h);
	return (1);
}

int	main(int c, char **v)
{
	t_vars	vars;
	t_game	game;

	if (c != 2)
		return (0);
	init_game_data(&game, v[1]);
	parsing(&game);
	ft_memset(&vars, 0, sizeof(t_vars));
	vars.info_map.line_len = game.x;
	vars.info_map.num_lines = game.y;
	vars.map = game.new_map_2d;
	vars.game = &game;
	init_vars(&vars);
	image_help(&vars, &game);
	vars.player_x = game.player_x;
	vars.player_y = game.player_y;
	vars.agl_p = game.init_angle;
	mlx_hook(vars.win, 3, 0, key_rel, &vars);
	mlx_hook(vars.win, 6, (1L << 17), mouse_mouvement, &vars);
	mlx_hook(vars.win, 2, 0, key_press, &vars);
	mlx_hook(vars.win, 17, 0, ft_close, &vars);
	mlx_loop_hook(vars.mlx, hook, &vars);
	mlx_loop(vars.mlx);
}
