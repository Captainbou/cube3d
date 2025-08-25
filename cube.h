#include <mlx.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/time.h>
#include <string.h>
# include <sys/errno.h>
#include "libft/libft.h"

// #define 
// #define 
// #define 
// #define 
typedef struct s_map
{
	int		count_c;
	int		num_lines;
	int		line_len;
	int		fd;

}			t_map;

typedef enum e_direction
{
	NORTH,
	SOUTH,
	EAST,
	WEST
}	t_direction;

typedef struct s_ray
{
	t_direction dir;
	int v_inter;
	int h_inter;
	double angle;
	double distance;
}	t_ray;

typedef struct s_image 
{
	void *img;
	int bits_per_pixel;
	int endianess;
	int size_len;
	int w;
	int h;
	char *img_ptr;
}	t_image;

typedef struct s_vars
{
	void	*mlx;
	void	*win;
	void	*text;
	double		player_x;
	double		player_y;
	int		index;
	void	*sprite;
	char	**map;
	char	**visited;
	void	*walls;
	void	*collect;
	void	*exit;
	int		moves;
	t_ray	*rays;
	t_image img_arr[4];
	t_image *img_text;
	t_image img;
	double	agl_p;
	int		collected;
	t_map	info_map;
	char	*num_moves;
	int		exit_code;
}			t_vars;

int			parser(char *file, t_vars *data);
int			check_map(t_vars *data);
int			steptwo_parsing(t_vars *data);
int			stepone_parsing(t_vars *data);
int			stepthree_parsing(t_vars *data);
int			ft_check_full_wall(char *str);
int			check_line(char *str);