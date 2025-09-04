
#include "./include/cub3d.h"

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

void init_vars(t_vars *data)
{
	data->index = 0;
	data->exit_code = 0;
	data->agl_p = 0;
	data->mlx = mlx_init();
	data->rays = malloc(sizeof(t_ray) * WIDTH);
    if(data->mlx)
    {
        data->win = mlx_new_window(data->mlx, WIDTH,
                    HEIGHT, "cub3d");
        data->img.img = mlx_new_image(data->mlx,WIDTH,HEIGHT);
        if(data->img.img)
            data->img.img_ptr = mlx_get_data_addr(data->img.img, &data->img.bits_per_pixel,&data->img.size_len, &data->img.endianess);
    }
    if(!data->mlx || !data->win || !data->rays || ! data->img.img || !data->img.img_ptr)
    {
        data->exit_code = 1;
        perror("Error\n");
        ft_close(data);
    }
}


int move_player(t_vars *d, double angle)
{
	double nx;
	double ny;
    int tx;
    int ty;

    nx = d->player_x + cos(angle) * SPEED;
    ny = d->player_y + sin(angle) * SPEED;
	tx = (int)(nx / TILE);
    ty = (int)(ny / TILE);
	if (tx > 0 && tx < d->game->x && ty > 0 && ty < d->game->y && d->map[ty][tx] != '1' && d->map[ty][tx] != ' ')
	{
		d->player_x = nx;
		d->player_y = ny;
	}
	return (0);
}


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
	if (key == 53) 
        ft_close(vars);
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
    
	if (vars->keys.w == 1)
        move_player(vars, vars->agl_p);           
	if (vars->keys.a == 1)  
        move_player(vars, vars->agl_p + M_PI);    
	if (vars->keys.s == 1)  
        move_player(vars, vars->agl_p + M_PI_2);  
	if (vars->keys.d== 1)  
        move_player(vars, vars->agl_p - M_PI_2);  
	if (vars->keys.right == 1)
         vars->agl_p = normalize_angle(vars->agl_p - 0.03);
	if (vars->keys.left == 1)
        vars->agl_p = normalize_angle(vars->agl_p + 0.03);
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

double distance_lenght(t_vars *data, t_cast r_vars)
{
    double    next_x;
    double    next_y;

    next_x = r_vars.x_intercept;
    next_y = r_vars.y_intercept;
    while ((int)(next_x / TILE) > 0
            && (int)(next_x / TILE) <= data->info_map.line_len
            && (int)(next_y / TILE) > 0
            && (int)(next_y / TILE) <= data->info_map.num_lines
            && (data->map[(int)(next_y / TILE)][(int)(next_x / TILE)] != '1'))
    {
        next_x += r_vars.x_step;
        next_y += r_vars.y_step;
    }
    return (sqrt((next_x - data->player_x) * (next_x - data->player_x) 
    + (next_y - data->player_y) * (next_y - data->player_y)));
}

double    get_h_hit(t_vars *data, int index)
{
    t_cast r_vars;
    
    if (fabs(sin(data->rays[index].angle)) < EPS)
        return (INFINITY);
    r_vars.y_intercept = floor(data->player_y / TILE) * TILE;
    if (sin(data->rays[index].angle) > 0)
    {
        r_vars.y_intercept += TILE;
        r_vars.y_step = TILE;
    }
    else
    {
        r_vars.y_intercept -= 0.0001;
        r_vars.y_step = -TILE;
    }
    r_vars.x_intercept = data->player_x + (r_vars.y_intercept - data->player_y) / tan(data->rays[index].angle);
    r_vars.x_step = r_vars.y_step / tan(data->rays[index].angle);
    return (distance_lenght(data,r_vars));
}
double get_v_hit(t_vars *data,int index)
{
    t_cast r_vars;

    if (fabs(cos(data->rays[index].angle)) < EPS)
        return INFINITY;
    r_vars.x_intercept = floor(data->player_x / TILE) * TILE;
    if (cos(data->rays[index].angle) > 0)
    {
        r_vars.x_intercept += TILE;
        r_vars.x_step = TILE;
    }
    else
    {
        r_vars.x_intercept -= 0.0001;
        r_vars.x_step = -TILE;
    }
    r_vars.y_intercept = data->player_y + (r_vars.x_intercept - data->player_x) * tan(data->rays[index].angle);
    r_vars.y_step = r_vars.x_step * tan(data->rays[index].angle);
    return (distance_lenght(data,r_vars));
}


void get_ray_distance(t_vars *data, int index)
{
    double hd = get_h_hit(data, index);
    double vd = get_v_hit(data, index);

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
        data->t_inf.wall_x = fmod(data->t_inf.hit_y, TILE) / TILE;
    else
        data->t_inf.wall_x = fmod(data->t_inf.hit_x, TILE) / TILE;
    data->t_inf.tex_x = (int)(data->t_inf.wall_x * data->img_text->w);
     data->t_inf.step_tex = (data->img_text->h) / data->t_inf.wallheight;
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
    int i;

    i = 0;
    data->t_inf.fov = 60 * (M_PI / 180);
    data->t_inf.start = data->agl_p - data->t_inf.fov / 2;
    data->t_inf.step = data->t_inf.fov / WIDTH;
	while (i < WIDTH)
    {
        data->rays[i].angle = normalize_angle(data->t_inf.start + i * data->t_inf.step);
        get_ray_distance(data, i);
        data->t_inf.prepdist = data->rays[i].distance * cos(data->rays[i].angle - data->agl_p);
        data->t_inf.projplane = (WIDTH) / (2 * tan(data->t_inf.fov/2));
        data->t_inf.wallheight = (TILE/data->t_inf.prepdist) * data->t_inf.projplane;
        data->t_inf.wallhstrip = (int)data->t_inf.wallheight;
        data->t_inf.walltop = ((HEIGHT) / 2) - data->t_inf.wallhstrip/2;
        if(data->t_inf.walltop < 0)
            data->t_inf.walltop = 0; 
        data->t_inf.wallbot = ((HEIGHT) / 2) + data->t_inf.wallhstrip/2;
        if(data->t_inf.wallbot > HEIGHT)
            data->t_inf.wallbot = HEIGHT;
        draw_texture(data,i++);
    }
}

void draw_floor_cieling(t_vars *data)
{
    int i;
    int j;

    i = 0;
    while(i < HEIGHT/2)
    {
        j = 0;
        while (j < WIDTH)
        {
            put_pixel_to_image(j,i,data->game->ceiling_c,data);
            j++;
        }
        i++;
    }
    while(i < HEIGHT)
    {
        j = 0;
        while (j < WIDTH)
        {
            put_pixel_to_image(j,i,data->game->floor_c,data);
            j++;
        }
        i++;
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


int init_texture(t_vars *vars,char *path,int dir)
{
    int i;

    i = 0;
    vars->img_arr[dir].img = mlx_xpm_file_to_image(vars->mlx, path,
    &vars->img_arr[dir].w, 
    &vars->img_arr[dir].h);
    if (!vars->img_arr[dir].img)
    {
        while(i < dir - 1)
            mlx_destroy_image(vars->mlx,vars->img_arr[i++].img);
        vars->exit_code = 1;
        ft_close(vars);
    }
    vars->img_arr[dir].img_ptr = mlx_get_data_addr(vars->img_arr[dir].img,
    &vars->img_arr[dir].bits_per_pixel,
    &vars->img_arr[dir].size_len,
    &vars->img_arr[dir].endianess);
    if (!vars->img_arr[dir].img_ptr)
    {
        while(i < dir)
            mlx_destroy_image(vars->mlx,vars->img_arr[i++].img);
        vars->exit_code = 1;
        ft_close(vars);
    }
    if(dir == WEST)
        vars->clean_flag = 1;
    return 0;
}

void f()
{
    system("leaks cub");
}


int main(int c, char **v)
{
	t_vars vars;
	t_game	game;
    // atexit(f);
	if (c != 2)
		return (0);
	init_game_data(&game, v[1]);
	parsing(&game);
	ft_memset(&vars, 0, sizeof(t_vars));
    vars.info_map.line_len=game.x;
    vars.info_map.num_lines=game.y;
	vars.map = game.new_map_2d;
    vars.game = &game;
	init_vars(&vars);
    init_texture(&vars,game.file_ea,EAST);
    init_texture(&vars,game.file_no,NORTH);
    init_texture(&vars,game.file_so,SOUTH);
    init_texture(&vars,game.file_we,WEST);
	vars.player_x =game.player_x;
	vars.player_y =game.player_y;
	vars.agl_p = game.init_angle;
	mlx_hook(vars.win, 3, 0, key_rel, &vars);
	mlx_hook(vars.win, 2, 0, key_press, &vars);
	mlx_hook(vars.win, 17, 0, ft_close, &vars);
	mlx_loop_hook(vars.mlx, hook, &vars);
	mlx_loop(vars.mlx);
}
