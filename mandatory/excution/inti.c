/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   inti.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mboulagh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 10:05:11 by mboulagh          #+#    #+#             */
/*   Updated: 2025/09/13 10:06:39 by mboulagh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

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

void	init_vars(t_vars *data)
{
	data->mouse_pos = WIDTH / 2;
	data->mlx = mlx_init();
	data->rays = malloc(sizeof(t_ray) * WIDTH);
	if (data->mlx)
	{
		data->win = mlx_new_window(data->mlx, WIDTH, HEIGHT, "cub3d");
		data->img.img = mlx_new_image(data->mlx, WIDTH, HEIGHT);
		if (data->img.img)
			data->img.img_ptr = mlx_get_data_addr(data->img.img,
					&data->img.bits_per_pixel, &data->img.size_len,
					&data->img.endianess);
	}
	if (!data->mlx || !data->win || !data->rays || !data->img.img
		|| !data->img.img_ptr)
	{
		data->exit_code = 1;
		perror("Error\n");
		ft_close(data);
	}
}

int	init_texture(t_vars *vars, char *path, int dir)
{
	int	i;

	i = 0;
	vars->img_arr[dir].img = mlx_xpm_file_to_image(vars->mlx, path,
			&vars->img_arr[dir].w, &vars->img_arr[dir].h);
	if (!vars->img_arr[dir].img)
	{
		while (i < dir - 1)
			mlx_destroy_image(vars->mlx, vars->img_arr[i++].img);
		vars->exit_code = 1;
		ft_close(vars);
	}
	vars->img_arr[dir].img_ptr = mlx_get_data_addr(vars->img_arr[dir].img,
			&vars->img_arr[dir].bits_per_pixel,
			&vars->img_arr[dir].size_len,
			&vars->img_arr[dir].endianess);
	if (!vars->img_arr[dir].img_ptr)
	{
		while (i < dir)
			mlx_destroy_image(vars->mlx, vars->img_arr[i++].img);
		vars->exit_code = 1;
		ft_close(vars);
	}
	if (dir == WEST)
		vars->clean_flag = 1;
	return (0);
}
