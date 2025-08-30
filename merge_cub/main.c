
#include "./include/cub3d.h"
#define SPEED 2
void    init_game_data(t_game *game, char *file)
{
    int    i;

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
static double normalize_angle(double angle)
{
    angle = fmod(angle, 2 * M_PI);
    if (angle < 0)
        angle += 2 * M_PI;
    return angle;
}

void init_vars(t_vars *data)
{
	data->index = 0;
	data->exit_code = 0;
	data->agl_p = 0;
	data->mlx = mlx_init();
	if (!data->mlx)
	{
		data->exit_code = 1;
	}
	data->win = mlx_new_window(data->mlx, WIDTH,
							   HEIGHT, "cub3d");
	data->rays = malloc(sizeof(t_ray) * WIDTH);
	if (!data->win)
	{
		free(data->mlx);
		data->mlx = NULL;
		data->exit_code = 1;
	}
	int i = 0;
	int j;
	data->img.img = mlx_new_image(data->mlx,WIDTH,HEIGHT);
    data->img.img_ptr = mlx_get_data_addr(data->img.img, &data->img.bits_per_pixel,&data->img.size_len, &data->img.endianess);
}


int move_player(t_vars *d, double angle)
{
	double nx;
	double ny;
    int tx;
    int ty;

    nx = d->player_x + cos(angle) * SPEED;
    ny = d->player_y + sin(angle) * SPEED;
	tx = (int)(nx / 32);
    ty = (int)(ny / 32);
	if (tx > 0 && tx < d->game->x && ty > 0 && ty < d->game->y && d->map[ty][tx] != '1' && d->map[ty][tx] != ' ')
	{
		d->player_x = nx;
		d->player_y = ny;
	}
	return (0);
}

int ft_move(int key, t_vars *d)
{
    static int flag;

	 if(!flag)
    {
        flag = 1;
	    if (key == 53) 
            exit(0);
	    if (key == 13) 
            return(flag = 0 ,move_player(d, d->agl_p));           
	    if (key == 1)  
            return(flag = 0 ,move_player(d, d->agl_p + M_PI));    
	    if (key == 2)  
            return(flag = 0 ,move_player(d, d->agl_p + M_PI_2));  
	    if (key == 0)  
            return(flag = 0 ,move_player(d, d->agl_p - M_PI_2));  
	    if (key == 123)
             d->agl_p = normalize_angle(d->agl_p - 0.1);
	    if (key == 124)
            d->agl_p = normalize_angle(d->agl_p + 0.1);
        flag = 0;
    }
	return (0);
}
int ft_move_(int key, t_vars *d)
{
    static int flag;

    if(!flag)
    {
        flag = 1;
	    if (key == 53) 
            exit(0);
	    if (key == 13) 
            return(flag = 0 ,move_player(d, d->agl_p));           
	    if (key == 1)  
            return(flag = 0 ,move_player(d, d->agl_p + M_PI));    
	    if (key == 2)  
            return(flag = 0 ,move_player(d, d->agl_p + M_PI_2));  
	    if (key == 0)  
            return(flag = 0 ,move_player(d, d->agl_p - M_PI_2));  
	    if (key == 123)
             d->agl_p = normalize_angle(d->agl_p - 0.1);
	    if (key == 124)
            d->agl_p = normalize_angle(d->agl_p + 0.1);
        flag = 0;
    }
	return (0);
}

int put_pixel_to_image(int x,int y,int color,t_vars *data)
{
	if(x < 0 || x > WIDTH || y < 0 || y > HEIGHT)
        return 1;
	char *pos = data->img.img_ptr + (y * data->img.size_len) + (x *( data->img.bits_per_pixel / 8));
	*(unsigned int*)pos = color;
	return 0;
}

double get_h_hit(t_vars *data ,int index)
{
    double angle = normalize_angle(data->rays[index].angle);
    if (fabs(sin(angle)) < EPS)
        return INFINITY;

    int facing_down = (sin(angle) > 0);

    double y_intercept = floor(data->player_y / 32.0) * 32.0;
    if (facing_down)
        y_intercept = y_intercept + 32.0;
    else
        y_intercept = y_intercept - 0.0001;

    double tan_angle = tan(angle);
    double x_intercept = data->player_x + (y_intercept - data->player_y) / tan_angle;

    double y_step;
    if (facing_down)
        y_step = 32.0;
    else
        y_step = -32.0;
    double x_step = y_step / tan_angle;

    double next_x = x_intercept;
    double next_y = y_intercept;
   
    while (1)
    {
        int map_x = (int)floor(next_x / 32.0);
        int map_y = (int)floor(next_y / 32.0);
        if (map_x < 0 || map_x >= data->info_map.line_len ||
            map_y < 0 || map_y >= data->info_map.num_lines)
            break;
        if (data->map[map_y][map_x] == '1')
            break;
        next_x = next_x + x_step;
        next_y = next_y + y_step;
    }

    double dx = next_x - data->player_x;
    double dy = next_y - data->player_y;
    return sqrt(dx * dx + dy * dy);
}
double get_v_hit(t_vars *data,int index)
{
    double angle = normalize_angle(data->rays[index].angle);
    if (fabs(cos(angle)) < EPS)
        return INFINITY;

    int facing_right = (cos(angle) > 0);

    double x_intercept = floor(data->player_x / 32.0) * 32.0;
    if (facing_right)
        x_intercept = x_intercept + 32.0;
    else
        x_intercept = x_intercept - 0.0001;

    double tan_angle = tan(angle);
    double y_intercept = data->player_y + (x_intercept - data->player_x) * tan_angle;

    double x_step;
    if (facing_right)
        x_step = 32.0;
    else
        x_step = -32.0;
    double y_step = x_step * tan_angle;

    double next_x = x_intercept;
    double next_y = y_intercept;

    while (1)
    {
        int map_x = (int)floor(next_x / 32.0);
        int map_y = (int)floor(next_y / 32.0);
        if (map_x < 0 || map_x >= data->info_map.line_len ||
            map_y < 0 || map_y >= data->info_map.num_lines)
            break;
        if (!data->map[map_y] || data->map[map_y][map_x] == '1')
            break;
        next_x = next_x + x_step;
        next_y = next_y + y_step;
    }

    double dx = next_x - data->player_x;
    double dy = next_y - data->player_y;
    return sqrt(dx * dx + dy * dy);
}


void draw_player_direction_line(t_vars *data, int index, double angle)
{
    double step_size = 0.1; 
    double i = 0;
    int x;
    int y;
    double hd = get_h_hit(data, index);
    double vd = get_v_hit(data, index);
    double length;

    if(hd < vd)
    {
        data->rays[index].distance= hd;
        data->rays[index].h_inter = 1;
    }
    else
    {

        data->rays[index].distance = vd;
        data->rays[index].h_inter = 0;
    }
}
int get_der(t_vars *data,int i)
{
if ( data->rays[i].h_inter == 0)
{
	if ( data->rays[i].angle > M_PI_2 &&  data->rays[i].angle < 3 * M_PI_2)
     return  WEST;   // facing left
    else
         return  EAST;   // facing right
	}
else if ( data->rays[i].h_inter == 1) // horizontal intersection
{
  	if ( data->rays[i].angle > 0 &&  data->rays[i].angle < M_PI)
    	   return  NORTH;  // facing up
	  else
  	     return  SOUTH;  // facing down
}
	return ( 0);
}
void draw_texture(t_vars *data,int i)
{
		data->rays[i].dir = get_der(data,i);
        data->img_text = &data->img_arr[data->rays[i].dir];
		data->text_info.hit_x = data->player_x + data->rays[i].distance * cos(data->rays[i].angle);
		data->text_info.hit_y = data->player_y + data->rays[i].distance * sin(data->rays[i].angle);
        if (data->rays[i].dir == EAST || data->rays[i].dir == WEST)
            data->text_info.wall_x = fmod(data->text_info.hit_y, 32) / 32.0;
        else
            data->text_info.wall_x = fmod(data->text_info.hit_x, 32) / 32.0;
        data->text_info.tex_x = (int)(data->text_info.wall_x * data->img_text->w);
         data->text_info.step_tex = (data->img_text->h) / data->text_info.wallheight;
        data->text_info.data_text_pos = 0.0;
        data->text_info.data_text_pos = (data->text_info.walltop - (HEIGHT) / 2 + data->text_info.wallheight / 2) * data->text_info.step_tex;
        for(int y = data->text_info.walltop ; y < data->text_info.wallbot;y++)
        {
            data->text_info.tex_y =(int)data->text_info.data_text_pos;
            data->text_info.data_text_pos += data->text_info.step_tex ;
            char *pos = data->img_text->img_ptr + (data->text_info.tex_y * data->img_text->size_len) + (data->text_info.tex_x *( data->img_text->bits_per_pixel / 8));
            data->text_info.color = *(unsigned int *)pos; // assuming RGBA or ARGB 32 bits
            put_pixel_to_image(i, y, data->text_info.color, data);
        }

}
void put_fov(t_vars *data)
{
    data->text_info.fov = 60.0 * (M_PI / 180.0);
    data->text_info.rays_count = WIDTH;
    if (data->text_info.rays_count <= 0)
        return;
    data->text_info.start = normalize_angle(data->agl_p - data->text_info.fov / 2.0);
    data->text_info.step = data->text_info.fov / (double)data->text_info.rays_count;
	for (int i = 0; i < data->text_info.rays_count; i++)
    {
        data->rays[i].angle = normalize_angle(data->text_info.start + i * data->text_info.step);
        draw_player_direction_line(data, i, data->rays[i].angle);
         data->text_info.prepdist = data->rays[i].distance * cos(data->rays[i].angle - data->agl_p);
        data->text_info.projplane = (WIDTH) / (2 * tan(data->text_info.fov / 2));
        data->text_info.wallheight = (32/data->text_info.prepdist) * data->text_info.projplane;
        data->text_info.wallhstrip = (int)data->text_info.wallheight;
        data->text_info.walltop = ((HEIGHT) / 2) - data->text_info.wallhstrip/2;
        if(data->text_info.walltop < 0)
            data->text_info.walltop = 0; 
        data->text_info.wallbot = ((HEIGHT) / 2) + data->text_info.wallhstrip/2;
        if(data->text_info.wallbot > HEIGHT)
            data->text_info.wallbot = HEIGHT;
        draw_texture(data,i);
    }
}

void draw_floor_cieling(t_vars *data)
{
	for (int  i = 0; i < HEIGHT/2 ; i++)
	{
		for (int j = 0; j < WIDTH ; j++)
		{
			put_pixel_to_image(j,i,data->game->ceiling_c,data);
		}
	}
	
	for (int  i = HEIGHT/2 ; i < HEIGHT ; i++)
	{
		for (int j = 0; j < WIDTH ; j++)
		{
			put_pixel_to_image(j,i,data->game->floor_c,data);
		}
	}
	
}

int hook( t_vars *data)	
{
    draw_floor_cieling(data);
	put_fov(data);
	mlx_put_image_to_window(data->mlx,data->win,data->img.img,0,0);
	return (1);
}

int ft_close()
{
	exit(0);
	return(0);
}

int main(int c, char **v)
{
	t_vars vars;
	t_game	game;
	if (c != 2)
		return (0);
	init_game_data(&game, v[1]);
	parsing(&game);
	memset(&vars, 0, sizeof(t_vars));
    vars.info_map.line_len=game.x;
    vars.info_map.num_lines=game.y;
	vars.map = game.new_map_2d;
    vars.game = &game;
	init_vars(&vars);
	vars.player_x =game.player_x;
	vars.player_y =game.player_y;
	vars.agl_p = game.init_angle;
	
	vars.img_arr[NORTH].img = mlx_xpm_file_to_image(vars.mlx, "texture/north_texture.xpm",
    &vars.img_arr[NORTH].w, &vars.img_arr[NORTH].h);
    vars.img_arr[NORTH].img_ptr = mlx_get_data_addr(vars.img_arr[NORTH].img,
    &vars.img_arr[NORTH].bits_per_pixel,
    &vars.img_arr[NORTH].size_len,
    &vars.img_arr[NORTH].endianess);

    vars.img_arr[EAST].img = mlx_xpm_file_to_image(vars.mlx, "texture/east_texture.xpm",
    &vars.img_arr[EAST].w, &vars.img_arr[EAST].h);
    vars.img_arr[EAST].img_ptr = mlx_get_data_addr(vars.img_arr[EAST].img,
    &vars.img_arr[EAST].bits_per_pixel,
    &vars.img_arr[EAST].size_len,
    &vars.img_arr[EAST].endianess);

    vars.img_arr[SOUTH].img = mlx_xpm_file_to_image(vars.mlx, "texture/south_texture.xpm",
        &vars.img_arr[SOUTH].w, &vars.img_arr[SOUTH].h);
    vars.img_arr[SOUTH].img_ptr = mlx_get_data_addr(vars.img_arr[SOUTH].img,
        &vars.img_arr[SOUTH].bits_per_pixel,
        &vars.img_arr[SOUTH].size_len,
        &vars.img_arr[SOUTH].endianess);

    vars.img_arr[WEST].img = mlx_xpm_file_to_image(vars.mlx, "texture/west_texture.xpm",
        &vars.img_arr[WEST].w, &vars.img_arr[WEST].h);
    vars.img_arr[WEST].img_ptr = mlx_get_data_addr(vars.img_arr[WEST].img,
        &vars.img_arr[WEST].bits_per_pixel,
        &vars.img_arr[WEST].size_len,
        &vars.img_arr[WEST].endianess);
     
	mlx_put_image_to_window(vars.mlx,vars.win,vars.img.img,0,0);
	mlx_hook(vars.win, 2, 0, ft_move, &vars);
	mlx_hook(vars.win, 3, 0, ft_move_, &vars);
	mlx_hook(vars.win, 17, 0, ft_close, &vars);
	mlx_loop_hook(vars.mlx, hook, &vars);
	mlx_loop(vars.mlx);
}
