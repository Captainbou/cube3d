/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 18:00:09 by mboulagh          #+#    #+#             */
/*   Updated: 2025/09/13 11:15:20 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include_bonus/cub3d_bonus.h"

int	ft_close(t_vars *data)
{
	int	i;

	i = 0;
	if (data->win)
		mlx_destroy_window(data->mlx, data->win);
	while (data->map[i])
		free(data->map[i++]);
	free(data->map);
	free(data->rays);
	exit(data->exit_code);
	return (0);
}

double	normalize_angle(double angle)
{
	angle = fmod(angle, 2 * M_PI);
	if (angle < 0)
		angle += 2 * M_PI;
	return (angle);
}

int	put_pixel_to_image(int x, int y, int color, t_vars *data)
{
	char	*pos;

	if (x < 0 || x > WIDTH || y < 0 || y > HEIGHT)
		return (1);
	pos = data->img.img_ptr + (y * data->img.size_len) + (x
			* (data->img.bits_per_pixel / 8));
	*(unsigned int *)pos = color;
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
	if (dir == 4)
		vars->clean_flag = 1;
	return (0);
}

void	image_help(t_vars *vars, t_game *game)
{
	init_texture(vars, game->file_no, NORTH);
	init_texture(vars, game->file_so, SOUTH);
	init_texture(vars, game->file_ea, EAST);
	init_texture(vars, game->file_we, WEST);
	init_texture(vars, "texture/door.xpm", 4);
	init_texture_ani(vars, "texture/frame1.xpm", 0);
	init_texture_ani(vars, "texture/frame2.xpm", 1);
	init_texture_ani(vars, "texture/frame3.xpm", 2);
	init_texture_ani(vars, "texture/frame4.xpm", 3);
	init_texture_ani(vars, "texture/frame5.xpm", 4);
}
