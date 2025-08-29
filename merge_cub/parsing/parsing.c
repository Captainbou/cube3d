/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mboulagh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 18:28:15 by mboulagh          #+#    #+#             */
/*   Updated: 2025/08/29 11:20:33 by mboulagh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

int	parse_f_c(t_game *game, int arg)
{
	static int	flor;
	static int	color;

	game->buff_2d = ft_split(game->buff, ' ');
	if (ac_split(game->buff_2d) != 2)
		puts_error(86);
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
		puts_error(1008);
	return (0);
}

int	hundle_arg(t_game *game)
{
	int	arg;

	game->buff_2d = ft_split(game->buff, ' ');
	if (ac_split(game->buff_2d) != 2 && !is_emty(game->buff))
		puts_error(80);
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
				printf("%s\n", game->buff);
				puts_error(8888);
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
	game->fds[flag_fd] = open(ft_split(game->file, '\n')[0], O_RDONLY);
	// if (!(game->fds[flag_fd] >= 0))
	// 	puts_error(2977);

	if (flag_fd == 1)
		game->file_we = ft_split(game->file, '\n')[0] ;
	else if (flag_fd == 2)
		game->file_so = ft_split(game->file, '\n')[0] ;
	else if (flag_fd == 3)
		game->file_no = ft_split(game->file, '\n')[0] ;
	else if (flag_fd == 4)
		game->file_ea = ft_split(game->file, '\n')[0] ;
		
	return (game->fds[flag_fd] >= 0);
}

int	parsing(t_game *game)
{
	if (!is_valid_ext(game, "cub", 0))
		return (puts_error(1));
	read_file_content(game);
	get_max_len(game);
	get_new_map(game);
	valid_map_char(game);
	return (1);
}
