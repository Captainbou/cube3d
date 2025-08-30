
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
    return ( 0);
}
int key_press(int key ,t_vars *vars)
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
    return 0;
}
int ft_move_(t_vars *vars)
{
    
	// if (vars->keys. == 53) 
    //     exit(0);
	if (vars->keys.w == 1)
        move_player(vars, vars->agl_p);           
	if (vars->keys.a == 1)  
        move_player(vars, vars->agl_p + M_PI);    
	if (vars->keys.s == 1)  
        move_player(vars, vars->agl_p + M_PI_2);  
	if (vars->keys.d== 1)  
        move_player(vars, vars->agl_p - M_PI_2);  
	if (vars->keys.right == 1)
         vars->agl_p = normalize_angle(vars->agl_p - 0.1);
	if (vars->keys.left == 1)
        vars->agl_p = normalize_angle(vars->agl_p + 0.1);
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
     return  WEST;
    else
         return  EAST;
	}
else if ( data->rays[i].h_inter == 1)
{
  	if ( data->rays[i].angle > 0 &&  data->rays[i].angle < M_PI)
    	   return  NORTH;
	  else
  	     return  SOUTH;
}
	return ( 0);
}
void draw_texture(t_vars *data,int i)
{
	data->rays[i].dir = get_der(data,i);
    data->img_text = &data->img_arr[data->rays[i].dir];
	data->t_inf.hit_x = data->player_x + data->rays[i].distance * cos(data->rays[i].angle);
	data->t_inf.hit_y = data->player_y + data->rays[i].distance * sin(data->rays[i].angle);
    if (data->rays[i].dir == EAST || data->rays[i].dir == WEST)
        data->t_inf.wall_x = fmod(data->t_inf.hit_y, 32) / 32.0;
    else
        data->t_inf.wall_x = fmod(data->t_inf.hit_x, 32) / 32.0;
    data->t_inf.tex_x = (int)(data->t_inf.wall_x * data->img_text->w);
     data->t_inf.step_tex = (data->img_text->h) / data->t_inf.wallheight;
    data->t_inf.data_text_pos = 0.0;
    data->t_inf.data_text_pos = (data->t_inf.walltop - (HEIGHT) / 2 
    + data->t_inf.wallheight / 2) * data->t_inf.step_tex;
    int y = data->t_inf.walltop;
    while (y < data->t_inf.wallbot)
    {
        data->t_inf.tex_y =(int)data->t_inf.data_text_pos;
        data->t_inf.data_text_pos += data->t_inf.step_tex ;
        char *pos = data->img_text->img_ptr + (data->t_inf.tex_y * data->img_text->size_len) 
        + (data->t_inf.tex_x *( data->img_text->bits_per_pixel / 8));
        data->t_inf.color = *(unsigned int *)pos;
        put_pixel_to_image(i, y++, data->t_inf.color, data);
    }
}
void put_fov(t_vars *data)
{
    data->t_inf.fov = 60.0 * (M_PI / 180.0);
    data->t_inf.rays_count = WIDTH;
    if (data->t_inf.rays_count <= 0)
        return;
    data->t_inf.start = normalize_angle(data->agl_p - data->t_inf.fov / 2.0);
    data->t_inf.step = data->t_inf.fov / (double)data->t_inf.rays_count;
	for (int i = 0; i < data->t_inf.rays_count; i++)
    {
        data->rays[i].angle = normalize_angle(data->t_inf.start + i * data->t_inf.step);
        draw_player_direction_line(data, i, data->rays[i].angle);
         data->t_inf.prepdist = data->rays[i].distance * cos(data->rays[i].angle - data->agl_p);
        data->t_inf.projplane = (WIDTH) / (2 * tan(data->t_inf.fov / 2));
        data->t_inf.wallheight = (32/data->t_inf.prepdist) * data->t_inf.projplane;
        data->t_inf.wallhstrip = (int)data->t_inf.wallheight;
        data->t_inf.walltop = ((HEIGHT) / 2) - data->t_inf.wallhstrip/2;
        if(data->t_inf.walltop < 0)
            data->t_inf.walltop = 0; 
        data->t_inf.wallbot = ((HEIGHT) / 2) + data->t_inf.wallhstrip/2;
        if(data->t_inf.wallbot > HEIGHT)
            data->t_inf.wallbot = HEIGHT;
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
    ft_move_(data);
	put_fov(data);
	mlx_put_image_to_window(data->mlx,data->win,data->img.img,0,0);
	return (1);
}

int ft_close()
{
	exit(0);
	return(0);
}
int init_texture(t_vars *vars,char *path,int derection)
{
    int i;

    i = 0;
    vars->img_arr[derection].img = mlx_xpm_file_to_image(vars->mlx, path,
    &vars->img_arr[derection].w, 
    &vars->img_arr[derection].h);
    if (!vars->img_arr[derection].img)
    {
        while(i < derection - 1)
            mlx_destroy_image(vars->mlx,vars->img_arr[i++].img);
    }
    vars->img_arr[derection].img_ptr = mlx_get_data_addr(vars->img_arr[derection].img,
    &vars->img_arr[derection].bits_per_pixel,
    &vars->img_arr[derection].size_len,
    &vars->img_arr[derection].endianess);
    if (!vars->img_arr[derection].img_ptr)
    {
        while(i < derection)
            mlx_destroy_image(vars->mlx,vars->img_arr[i++].img);
    }
    return 0;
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
    init_texture(&vars,game.file_ea,EAST);
    init_texture(&vars,game.file_no,NORTH);
    init_texture(&vars,game.file_so,SOUTH);
    init_texture(&vars,game.file_we,WEST);     
	mlx_put_image_to_window(vars.mlx,vars.win,vars.img.img,0,0);
	mlx_hook(vars.win, 3, 0, key_rel, &vars);
	mlx_hook(vars.win, 2, 0, key_press, &vars);
	mlx_hook(vars.win, 17, 0, ft_close, &vars);
	mlx_loop_hook(vars.mlx, hook, &vars);
	mlx_loop(vars.mlx);
}
