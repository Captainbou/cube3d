/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mboulagh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 18:00:09 by mboulagh          #+#    #+#             */
/*   Updated: 2025/09/07 18:00:11 by mboulagh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

int ft_close(t_vars *data)
{
    if(data->win)
	    mlx_destroy_window(data->mlx,data->win);
    if(data->clean_flag)
    {
        mlx_destroy_image(data->mlx,data->img_arr[0].img);
        mlx_destroy_image(data->mlx,data->img_arr[1].img);
        mlx_destroy_image(data->mlx,data->img_arr[2].img);
        mlx_destroy_image(data->mlx,data->img_arr[3].img);
        mlx_destroy_image(data->mlx,data->img.img);
    }
    free(data->map);
    free(data->rays);
    exit(data->exit_code);
	return(0);
}

double normalize_angle(double angle)
{
    angle = fmod(angle, 2 * M_PI);
    if (angle < 0)
        angle += 2 * M_PI;
    return angle;
}

int put_pixel_to_image(int x,int y,int color,t_vars *data)
{
	if(x < 0 || x > WIDTH || y < 0 || y > HEIGHT)
        return 1;
	char *pos = data->img.img_ptr + (y * data->img.size_len) + (x *( data->img.bits_per_pixel / 8));
	*(unsigned int*)pos = color;
	return 0;
}
