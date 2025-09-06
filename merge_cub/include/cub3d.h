/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mboulagh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 17:50:32 by mboulagh          #+#    #+#             */
/*   Updated: 2025/09/05 15:54:06 by mboulagh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <mlx.h>
# include <math.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include <sys/time.h>
# include <string.h>
# include <sys/errno.h>
# include <libc.h>

# define SPEED      2
# define EPS        1e-6
# define TILE       32
# define WIDTH      1080
# define HEIGHT     720
# define MAP_C      " \n01SNWE"
# define IS_PLAYER  "SNWE"
# define MAP_FD     0
# define NO         1
# define SO         2
# define WE         3
# define EA         4
# define F          5
# define C          6

typedef struct s_game	t_game;

typedef struct s_map
{
	int	count_c;
	int	num_lines;
	int	line_len;
	int	fd;
}	t_map;

typedef struct s_keys
{
	int	w;
	int	s;
	int	a;
	int	d;
	int	left;
	int	right;
	int space;
}	t_keys;

typedef struct s_texture_vars
{
	double	fov;
	double	start;
	double	step;
	double	prepdist;
	double	projplane;
	double	wallheight;
	double	hit_x;
	double	hit_y;
	double	wall_x;
	double	step_tex;
	double	data_text_pos;
	int		rays_count;
	int		wallhstrip;
	int		walltop;
	int		wallbot;
	int		tex_x;
	int		tex_y;
	int		color;
}	t_texture_vars;

typedef enum e_direction
{
	NORTH,
	SOUTH,
	EAST,
	WEST
}	t_direction;

typedef struct s_cast
{
	double    y_intercept;
    double    x_intercept;
    double    y_step;
    double    x_step;
}	t_cast;

typedef struct s_ray
{
	t_direction dir;
	int h_inter;
	double angle;
	double distance;
}	t_ray;

typedef struct s_image
{
	void	*img;
	int		bits_per_pixel;
	int		endianess;
	int		size_len;
	int		w;
	int		h;
	char	*img_ptr;
}	t_image;

typedef struct s_vars
{
	t_keys			keys;
	void			*mlx;
	int				mouse_pos;
	void			*win;
	double			player_x;
	double			player_y;
	int				index;
	char			**map;
	t_texture_vars	t_inf;
	t_ray			*rays;
	t_image			img_arr[4];
	t_image			an_arr[6];
	
	t_image			*img_text;
	t_image			img;
	double			agl_p;
	t_map			info_map;
	int				exit_code;
	int				clean_flag;
	t_game			*game;
}	t_vars;

typedef struct s_malloc
{
	void			*ptr;
	struct s_malloc	*next;
}	t_malloc;

void	*ft_malloc(size_t size);
void	free_malloc_list(int status);

typedef struct s_game
{
	char	**map_2d;
	char	**new_map_2d;
	char	*map_1d;
	int		x;
	char	player_char;
	int		player;
	double	init_angle;
	int		player_x;
	int		player_y;
	int		y;
	char	*file;
	char	*buff;
	char	**buff_2d;
	int		fd;
	char	*content;
	char	**content_2d;
	char	*file_no;
	char	*file_so;
	char	*file_we;
	char	*file_ea;
	int		fd_no;
	int		fd_so;
	int		fd_we;
	int		fd_ea;
	int		is_f;
	int		is_c;
	int		path;
	int		f_c;
	int		fds[5];
	int		floor[3];
	int		color[3];
	int		floor_c;
	int		ceiling_c;
}	t_game;

void    *ft_memcpy(void *dst, void *src, size_t n);
void    *ft_memset(void *b, int c, size_t len);
int        ft_atoi(char *str);
void    ft_bzero(void *s, size_t n);
void    *ft_calloc(size_t count, size_t size);
char    **ft_split(char *s, char c);
int        ft_strncmp(char *s1, char *s2, size_t n);
char    *ft_strrchr(char *str, int c);
char    *ft_substr(char *s, unsigned int start, size_t len);
char    *ft_strjoin(char *s1, char *s2);
int        ft_strlen(char *s);
char    *ft_strchr(char *str, char c);
char    *ft_strdup(char *s1);
char    *get_next_line(int fd);
size_t    ft_strlcpy(char *dst, char *src, size_t n);
int		parsing(t_game *game);
void	get_max_len(t_game *game);
int		get_new_map(t_game *game);
int		valid_map_char(t_game *game);
int		puts_error(int flag_exit);
void	tab_to_space(char *buff);
int		ac_split(char **av);
int		is_emty(char *str);
int		is_arg(char *arg, t_game *game);
int		hundle_texture_file(t_game *game, int arg);
void	help_color(t_game *game, int arg, char **args);
int		is_valid_color(t_game *game, int arg);
void	print_grid(char **grid);
int		is_valid_ext(t_game *game, char *ext, int flag_fd);
int ft_close(t_vars *data);
double normalize_angle(double angle);
double distance_lenght(t_vars *data, t_cast r_vars);
double    get_h_hit(t_vars *data, int index);
double get_v_hit(t_vars *data,int index);
void get_ray_distance(t_vars *data, int index);
int get_der(t_vars *data,int i);
int move_player(t_vars *d, double angle);
int key_rel(int key ,t_vars *vars);
int key_press(int key ,t_vars *vars);
int ft_move_(t_vars *vars);
void    init_game_data(t_game *game, char *file);
void init_vars(t_vars *data);
int init_texture(t_vars *vars,char *path,int dir);
int put_pixel_to_image(int x,int y,int color,t_vars *data);


#endif
