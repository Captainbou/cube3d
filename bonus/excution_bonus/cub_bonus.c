/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub_bonus.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mboulagh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 16:38:19 by zbouchra          #+#    #+#             */
/*   Updated: 2025/09/13 09:05:01 by mboulagh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include_bonus/cub3d_bonus.h"

void	draw_texture(t_vars *data, int i)
{
	int		y;
	char	*pos;

	data->rays[i].dir = get_der(data, i);
	data->img_text = &data->img_arr[data->rays[i].dir];
	if (data->rays[i].is_door_h == 1 || data->rays[i].is_door_v == 1)
		data->img_text = &data->img_arr[4];
	data->t_inf.hit_x = data->player_x + data->rays[i].distance
		* cos(data->rays[i].angle);
	data->t_inf.hit_y = data->player_y + data->rays[i].distance
		* sin(data->rays[i].angle);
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
		data->t_inf.prepdist = data->rays[i].distance * cos(data->rays[i].angle
				- data->agl_p);
		data->t_inf.projplane = (WIDTH) / (2 * tan(data->t_inf.fov / 2));
		data->t_inf.wallheight = (TILE / data->t_inf.prepdist)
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

int	hook(t_vars *data)
{
	static int	frame = 0;
	static int	tick = 0;
	static int	viseted = 0;
	int			y;
	double		start_map_x;
	double		start_map_y;
	int			x;
	double		current_map_x;
	int			x_map;
	int			y_map;

	draw_floor_cieling(data);
	ft_move_(data);
	put_fov(data);
	y = 0;
	start_map_x = data->player_x - (2.5 * 32);
	start_map_y = data->player_y - (2.5 * 32);
	while (y < (5 * 32))
	{
		x = 0;
		current_map_x = start_map_x;
		while (x < (5 * 32))
		{
			x_map = (int)(current_map_x / 32);
			y_map = (int)(start_map_y / 32);
			if (x <= ((5 * 32) / 2) + 5 && x >= ((5 * 32) / 2) - 5 && (y <= ((5
							* 32) / 2) + 5 && y >= ((5 * 32) / 2) - 5))
				put_pixel_to_image(x, y, 0xFF0000, data);
			else if (data->map[y_map] && data->map[y_map][x_map] == '1')
				put_pixel_to_image(x, y, 0, data);
			else if (data->map[y_map] && data->map[y_map][x_map] == 'D')
				put_pixel_to_image(x, y, 0x00FF00, data);
			else if (data->map[y_map] && data->map[y_map][x_map] == 'O')
				put_pixel_to_image(x, y, 0x0000FF, data);
			else
				put_pixel_to_image(x, y, 0xFFFFFF, data);
			current_map_x++;
			x++;
		}
		start_map_y++;
		y++;
	}
	// put_pixel_to_image(x / 2, y/2, 0, data);
	mlx_put_image_to_window(data->mlx, data->win, data->img.img, 0, 0);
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
	mlx_put_image_to_window(data->mlx, data->win, data->an_arr[frame].img,
		(WIDTH / 2) - (data->an_arr[frame].w / 2), HEIGHT
		- data->an_arr[frame].h);
	return (1);
}

int	mouse_mouvement(int x, int y, t_vars *data)
{
	static int	f;

	(void)y;
	if (x == data->mouse_pos && f == 0)
		data->agl_p += 0.06;
	else if (x == data->mouse_pos && f == 1)
		data->agl_p -= 0.06;
	else if (abs(x - data->mouse_pos) < 7)
		return (0);
	if (x > data->mouse_pos)
		data->agl_p += 0.06;
	else if (x < data->mouse_pos)
		data->agl_p -= 0.06;
	data->mouse_pos = x;
	if (x > WIDTH / 2)
		f = 0;
	else
		f = 1;
	return (0);
}
int	init_texture_ani(t_vars *vars, char *path, int dir)
{
	int	i;

	i = 0;
	vars->an_arr[dir].img = mlx_xpm_file_to_image(vars->mlx, path,
			&vars->an_arr[dir].w, &vars->an_arr[dir].h);
	if (!vars->an_arr[dir].img)
	{
		while (i < dir - 1)
			mlx_destroy_image(vars->mlx, vars->an_arr[i++].img);
		vars->exit_code = 1;
		ft_close(vars);
	}
	if (dir == WEST)
		vars->clean_flag = 1;
	return (0);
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
	init_texture(&vars, game.file_no, NORTH);
	init_texture(&vars, game.file_so, SOUTH);
	init_texture(&vars, game.file_ea, EAST);
	init_texture(&vars, game.file_we, WEST);
	init_texture(&vars, "texture/door.xpm", 4);
	init_texture_ani(&vars, "texture/frame1.xpm", 0);
	init_texture_ani(&vars, "texture/frame2.xpm", 1);
	init_texture_ani(&vars, "texture/frame3.xpm", 2);
	init_texture_ani(&vars, "texture/frame4.xpm", 3);
	init_texture_ani(&vars, "texture/frame5.xpm", 4);
	// vars.door.img = mlx_xpm_file_to_image(vars.mlx, "door.xpm",
	// &vars.door.w,
	// &vars.door.h);
	// if(vars.door.img)
	//     puts("hh");
	vars.player_x = game.player_x;
	vars.player_y = game.player_y;
	vars.agl_p = game.init_angle;
	// mlx_put_image_to_window(vars.mlx,vars.win,vars.an_arr[4].img,0,0);
	mlx_hook(vars.win, 3, 0, key_rel, &vars);
	mlx_hook(vars.win, 6, (1L << 17), mouse_mouvement, &vars);
	mlx_hook(vars.win, 2, 0, key_press, &vars);
	mlx_hook(vars.win, 17, 0, ft_close, &vars);
	mlx_loop_hook(vars.mlx, hook, &vars);
	mlx_loop(vars.mlx);
}
