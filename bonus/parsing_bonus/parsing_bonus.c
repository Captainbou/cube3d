/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 18:28:15 by mboulagh          #+#    #+#             */
/*   Updated: 2025/09/13 11:16:59 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include_bonus/cub3d_bonus.h"

int	parse_f_c(t_game *game, int arg)
{
	static int	flor;
	static int	color;

	game->buff_2d = ft_split(game->buff, ' ');
	if (ac_split(game->buff_2d) != 2)
		puts_error("only one of WE , NO , SO , WE ||  F , C \
		\nOR only one argument");
	if (arg == F && !flor)
	{
		flor = 1;
		is_valid_color(game, arg);
		game->f_c--;
	}
	else if (arg == C && !color)
	{
		color = 1;
		is_valid_color(game, arg);
		game->f_c--;
	}
	else
		puts_error("only one of WE , NO , SO , WE OR F , C ");
	return (0);
}

int	hundle_arg(t_game *game)
{
	int	arg;
	int	i;

	i = 0;
	game->buff_2d = ft_split(game->buff, ' ');
	if (ac_split(game->buff_2d) != 2 && !is_emty(game->buff))
	{
		puts_error("only one of WE , NO , SO , WE ||  F , C \n \
		OR only one argument");
	}
	else if (is_emty(game->buff))
	{
		while (game->buff[i])
		{
			if (game->buff[i++] == ' ')
				puts_error("the element can be separated only by empty line\n");
		}
	}
	game->buff_2d[0] = ft_strncpy(game->buff_2d[0], game->buff, 1);
	arg = is_arg(game->buff_2d[0], game);
	if (arg == F || arg == C)
		parse_f_c(game, arg);
	else if (arg == NO || arg == SO || arg == WE || arg == EA)
		hundle_texture_file(game, arg);
	return (1);
}

void	read_file_content(t_game *game)
{
	int			i;
	static int	visited;

	i = 0;
	while (1)
	{
		game->buff = get_next_line(game->fds[0]);
		if (!game->buff)
			break ;
		if (game->path == 0 && game->f_c == 0)
		{
			if (is_emty(game->buff) && visited)
			{
				puts_error("empty line in map");
			}
			else if (!is_emty(game->buff))
			{
				visited = 1;
				game->map_1d = ft_strjoin(game->map_1d, game->buff);
			}
		}
		else
			hundle_arg(game);
	}
}

int	is_valid_ext(t_game *game, char *ext, int flag_fd)
{
	if ((!game->file || !ext) && !ft_strrchr(game->file, '.'))
		return (0);
	if (ft_strlen(game->file) <= ft_strlen(ext) + 1)
		return (0);
	if (ft_strncmp(ft_strrchr(game->file, '.') + 1, ext, ft_strlen(ext)) != 0)
		return (0);
	if (flag_fd == 0)
		game->fds[flag_fd] = open(ft_split(game->file, '\n')[0], O_RDONLY);
	if (!(game->fds[flag_fd] >= 0))
		puts_error("open failed");
	if (flag_fd == 1)
		game->file_no = ft_split(game->file, '\n')[0];
	else if (flag_fd == 2)
		game->file_so = ft_split(game->file, '\n')[0];
	else if (flag_fd == 3)
		game->file_we = ft_split(game->file, '\n')[0];
	else if (flag_fd == 4)
		game->file_ea = ft_split(game->file, '\n')[0];
	return (game->fds[flag_fd] >= 0);
}

int	parsing(t_game *game)
{
	if (!is_valid_ext(game, "cub", 0))
		return (puts_error("map in format *.cub"));
	read_file_content(game);
	close(game->fds[0]);
	get_max_len(game);
	get_new_map(game);
	valid_map_char(game);
	return (1);
}
