/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 19:47:29 by mboulagh          #+#    #+#             */
/*   Updated: 2025/09/02 12:57:15 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./include/cub3d.h"

void	init_game_data(t_game *game, char *file)
{
	int	i;

	game->file = file;
	game->file_no = NULL;
	game->file_so = NULL;
	game->file_we = NULL;
	game->file_ea = NULL;
	game->path = 4;
	game->f_c = 2;
	game->content = "";
	game->map_1d = "";
	game->buff = "";
	i = 0;
	while (i < 5)
	{
		game->fds[i] = 0;
		i++;
	}
}

static double	normalize_angle(double angle)
{
	angle = fmod(angle, 2 * M_PI);
	if (angle < 0)
		angle += 2 * M_PI;
	return (angle);
}

void	init_vars(t_vars *data)
{
	int	i;
	int	j;

	data->index = 0;
	data->exit_code = 0;
	data->agl_p = 0;
	data->mlx = mlx_init();
	if (!data->mlx)
		data->exit_code = 1;
	data->win = mlx_new_window(data->mlx, WIDTH, HEIGHT, "cub3d");
	data->rays = malloc(sizeof(t_ray) * WIDTH);
	if (!data->win)
	{
		free(data->mlx);
		data->mlx = NULL;
		data->exit_code = 1;
	}
	i = 0;
	data->img.img = mlx_new_image(data->mlx, WIDTH, HEIGHT);
	data->img.img_ptr = mlx_get_data_addr(data->img.img,
			&data->img.bits_per_pixel, &data->img.size_len,
			&data->img.endianess);
}

int	move_player(t_vars *d, double angle)
{
	double	nx;
	double	ny;
	int		tx;
	int		ty;

	nx = d->player_x + cos(angle) * SPEED;
	ny = d->player_y + sin(angle) * SPEED;
	tx = (int)(nx / 32);
	ty = (int)(ny / 32);
	if (tx > 0 && tx < d->game->x && ty > 0 && ty < d->game->y
		&& d->map[ty][tx] != '1' && d->map[ty][tx] != ' ')
	{
		d->player_x = nx;
		d->player_y = ny;
	}
	return (0);
}

// int ft_move(int key, t_vars *d)
// {
//     static int flag;

// 	 if(!flag)
//     {
//         flag = 1;
// 	    if (key == 53) 
//             exit(0);
// 	    if (key == 13) 
//             return(flag = 0 ,move_player(d, vars->agl_p));           
// 	    if (key == 1)  
//             return(flag = 0 ,move_player(d, vars->agl_p + M_PI));    
// 	    if (key == 2)  
//             return(flag = 0 ,move_player(d, vars->agl_p + M_PI_2));  
// 	    if (key == 0)  
//             return(flag = 0 ,move_player(d, vars->agl_p - M_PI_2));  
// 	    if (key == 123)
//              vars->agl_p = normalize_angle(vars->agl_p - 0.1);
// 	    if (key == 124)
//             vars->agl_p = normalize_angle(vars->agl_p + 0.1);
//         flag = 0;
//     }
// 	return (0);
// }
int key_rel(int key ,t_vars *vars)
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
	if (key == 53)
		exit(0);
	return (0);
}

int	key_press(int key, t_vars *vars)
{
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
		vars->agl_p = normalize_angle(vars->agl_p - 0.1);
	if (vars->keys.left == 1)
		vars->agl_p = normalize_angle(vars->agl_p + 0.1);
	return (0);
}

int	put_pixel_to_image(int x, int y, int color, t_vars *data)
{
	char	*pos;

	if (x < 0 || x > WIDTH || y < 0 || y > HEIGHT)
		return (1);
	pos = data->img.img_ptr + (y * data->img.size_len)
		+ (x * (data->img.bits_per_pixel / 8));
	*(unsigned int *)pos = color;
	return (0);
}

double distance_lenght(t_vars *data, t_cast r_vars)
{
    double    next_x;
    double    next_y;

    next_x = r_vars.x_intercept;
    next_y = r_vars.y_intercept;
    while ((int)(next_x / 32.0) > 0
            && (int)(next_x / 32.0) <= data->info_map.line_len
            && (int)(next_y / 32.0) > 0
            && (int)(next_y / 32.0) <= data->info_map.num_lines
            && (data->map[(int)(next_y / 32.0)][(int)(next_x / 32.0)] != '1'))
    {
        next_x += r_vars.x_step;
        next_y += r_vars.y_step;
    }
    return (sqrt((next_x - data->player_x) * (next_x - data->player_x) + (next_y - data->player_y) * (next_y - data->player_y)));
}

double    get_h_hit(t_vars *data, int index)
{
    t_cast r_vars;
    
    if (fabs(sin(data->rays[index].angle)) < EPS)
        return (INFINITY);
    r_vars.y_intercept = floor(data->player_y / 32.0) * 32.0;
    if (sin(data->rays[index].angle) > 0)
    {
        r_vars.y_intercept += 32.0;
        r_vars.y_step = 32.0;
    }
    else
    {
        r_vars.y_intercept -= 0.0001;
        r_vars.y_step = -32.0;
    }
    r_vars.x_intercept = data->player_x + (r_vars.y_intercept - data->player_y) / tan(data->rays[index].angle);
    r_vars.x_step = r_vars.y_step / tan(data->rays[index].angle);
    
    return (distance_lenght(data,r_vars));
}

double	get_v_hit(t_vars *data, int index)
{
    t_cast r_vars;

    if (fabs(cos(data->rays[index].angle)) < EPS)
        return INFINITY;

    r_vars.x_intercept = floor(data->player_x / 32.0) * 32.0;

    double x_step;
    if (cos(data->rays[index].angle) > 0)
    {
        r_vars.x_intercept = r_vars.x_intercept + 32.0;
        r_vars.x_step = 32.0;
    }
    else
    {
        r_vars.x_intercept = r_vars.x_intercept - 0.0001;
        r_vars.x_step = -32.0;
    }
    r_vars.y_intercept = data->player_y + (r_vars.x_intercept - data->player_x) * tan(data->rays[index].angle);
    r_vars.y_step = r_vars.x_step * tan(data->rays[index].angle);
    return (distance_lenght(data,r_vars));
}

void	draw_player_direction_line(t_vars *data, int index, double angle)
{
	double	step_size;
	int		x;
	int		y;
	double	hd;
	double	vd;

	step_size = 0.1;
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
		if (data->rays[i].angle > M_PI_2
			&& data->rays[i].angle < 3 * M_PI_2)
			data->rays[i].dir = WEST;
		else
			data->rays[i].dir = EAST;
	}
	else if (data->rays[i].h_inter == 1)
	{
		if (data->rays[i].angle > 0 && data->rays[i].angle < M_PI)
			data->rays[i].dir = NORTH;
		else
			data->rays[i].dir = SOUTH;
	}
	data->img_text = &data->img_arr[data->rays[i].dir];
	data->t_inf.hit_x = data->player_x + data->rays[i].distance
		* cos(data->rays[i].angle);
	data->t_inf.hit_y = data->player_y + data->rays[i].distance
		* sin(data->rays[i].angle);
	return (0);
}

void	draw_texture(t_vars *data, int i)
{
	int		y;
	char	*pos;

	get_der(data, i);
	if (data->rays[i].dir == EAST || data->rays[i].dir == WEST)
		data->t_inf.wall_x = fmod(data->t_inf.hit_y, 32) / 32.0;
	else
		data->t_inf.wall_x = fmod(data->t_inf.hit_x, 32) / 32.0;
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

	data->t_inf.fov = 60.0 * (M_PI / 180.0);
	data->t_inf.start = normalize_angle(data->agl_p - data->t_inf.fov / 2.0);
	data->t_inf.step = data->t_inf.fov / (double)WIDTH;
	i = 0;
	while (i < WIDTH)
	{
		data->rays[i].angle = normalize_angle(data->t_inf.start
				+ i * data->t_inf.step);
		draw_player_direction_line(data, i, data->rays[i].angle);
		data->t_inf.prepdist = data->rays[i].distance
			* cos(data->rays[i].angle - data->agl_p);
		data->t_inf.projplane = (WIDTH) / (2 * tan(data->t_inf.fov / 2));
		data->t_inf.wallheight = (32 / data->t_inf.prepdist)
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
			put_pixel_to_image(j++, i, data->game->ceiling_c, data);
		i++;
	}
	while (i < HEIGHT)
	{
		j = 0;
		while (j < WIDTH)
			put_pixel_to_image(j++, i, data->game->floor_c, data);
		i++;
	}
}

int	hook(t_vars *data)
{
	draw_floor_cieling(data);
	ft_move_(data);
	put_fov(data);
	mlx_put_image_to_window(data->mlx, data->win, data->img.img, 0, 0);
	return (1);
}

int	ft_close(void)
{
	exit (0);
	return (0);
}

int	init_texture(t_vars *vars, char *path, int derection)
{
	int	i;

	i = 0;
	vars->img_arr[derection].img = mlx_xpm_file_to_image(vars->mlx, path,
			&vars->img_arr[derection].w,
			&vars->img_arr[derection].h);
	if (!vars->img_arr[derection].img)
	{
		while (i < derection - 1)
			mlx_destroy_image(vars->mlx, vars->img_arr[i++].img);
		printf("fails to open image\n");
		exit(1);
	}
	vars->img_arr[derection].img_ptr = mlx_get_data_addr(
			vars->img_arr[derection].img,
			&vars->img_arr[derection].bits_per_pixel,
			&vars->img_arr[derection].size_len,
			&vars->img_arr[derection].endianess);
	if (!vars->img_arr[derection].img_ptr)
	{
		while (i < derection)
			mlx_destroy_image(vars->mlx, vars->img_arr[i++].img);
	}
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
	memset(&vars, 0, sizeof(t_vars));
	vars.info_map.line_len = game.x;
	vars.info_map.num_lines = game.y;
	vars.map = game.new_map_2d;
	vars.game = &game;
	init_vars(&vars);
	vars.player_x = game.player_x;
	vars.player_y = game.player_y;
	vars.agl_p = game.init_angle;
	init_texture(&vars, game.file_no, NORTH);
	init_texture(&vars, game.file_so, SOUTH);
	init_texture(&vars, game.file_ea, EAST);
	init_texture(&vars, game.file_we, WEST);
	mlx_put_image_to_window(vars.mlx, vars.win, vars.img.img, 0, 0);
	mlx_hook(vars.win, 3, 0, key_rel, &vars);
	mlx_hook(vars.win, 2, 0, key_press, &vars);
	mlx_hook(vars.win, 17, 0, ft_close, &vars);
	mlx_loop_hook(vars.mlx, hook, &vars);
	mlx_loop(vars.mlx);
	return (0);
}
