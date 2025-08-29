#include "cube.h"

#define EPS 1e-6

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
	data->win = mlx_new_window(data->mlx, (data->info_map.line_len) * 32,
							   (data->info_map.num_lines-1) * 32, "cub3d");
	data->rays = malloc(sizeof(t_ray) * data->info_map.line_len *32);
	if (!data->win)
	{
		free(data->mlx);
		data->mlx = NULL;
		data->exit_code = 1;
	}
	int i = 0;
	int j;
	while (data->map[i])
	{
		j = 0;
		while (data->map[i][j])
		{
			if (data->map[i][j] == 'P')
			{
				data->player_y = (i * 32) + 16;
				data->player_x = (j * 32) + 16;
			}
			j++;
		}
		i++;
	}
	data->img.img = mlx_new_image(data->mlx,(data->info_map.line_len)*32,data->info_map.num_lines*32);
	// init_paths(data);
}


void ft_move(int keycode, t_vars *data)
{
double speed = 10;
    double next_x;
	double next_y;
	int tile_x;
	int tile_y;
		if (keycode == 53)
			exit(1);
			// wsda
    if (keycode == 13) //'W'
    {
		next_x = data->player_x + cos(data->agl_p) * speed;
		next_y = data->player_y + sin(data->agl_p) * speed;
		tile_x = next_x / 32;
		tile_y = next_y / 32;
		if(data->map[tile_y][tile_x] != '1')
		{
			data->player_x += cos(data->agl_p) * speed;
			data->player_y += sin(data->agl_p) * speed;
		}
    }
    else if (keycode == 1) //'S'
    {
		next_x = data->player_x - cos(data->agl_p) * speed;
		next_y = data->player_y - sin(data->agl_p) * speed;
		tile_x = (int)next_x / 32;
		tile_y = (int)next_y / 32;
		if(data->map[tile_y][tile_x] != '1')
		{
        	data->player_x -= cos(data->agl_p) * speed;
        	data->player_y -= sin(data->agl_p) * speed;
		}
    }
	else if (keycode == 2) // 'D' - strafe right
	{
    next_x = data->player_x + cos(data->agl_p + M_PI_2) * speed;
    next_y = data->player_y + sin(data->agl_p + M_PI_2) * speed;
    tile_x = (int)(next_x / 32);
    tile_y = (int)(next_y / 32);
    if (data->map[tile_y][tile_x] != '1')
    {
        data->player_x = next_x;
        data->player_y = next_y;
    }
	}
	else if (keycode == 0) // 'A' - strafe left
	{
    next_x = data->player_x + cos(data->agl_p - M_PI_2) * speed;
    next_y = data->player_y + sin(data->agl_p - M_PI_2) * speed;
    tile_x = (int)(next_x / 32);
    tile_y = (int)(next_y / 32);
    if (data->map[tile_y][tile_x] != '1')
    {
        data->player_x = next_x;
        data->player_y = next_y;
    }
	}
    else if (keycode == 123) 
    {
        data->agl_p =normalize_angle(data->agl_p - 0.1); 
    }
    else if (keycode == 124) 
    {
        data->agl_p =normalize_angle(data->agl_p + 0.1);
    }
    
}

int put_pixel_to_image(int x,int y,int color,t_vars *data)
{
	if(x < 0 || x > (data->info_map.line_len)*32 || y < 0 || y > data->info_map.num_lines*32)
			return 1;
	
	data->img.img_ptr = mlx_get_data_addr(data->img.img, &data->img.bits_per_pixel,&data->img.size_len, &data->img.endianess);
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
    // while(i < data->rays[index].distance)
    // {
    //     x = data->player_x + (cos(angle) * i);
    //     y = data->player_y + (sin(angle) * i);
        
    //     if(put_pixel_to_image(x,y,0x00FF00,data))
    //         break;
        
    //     i+=step_size;
    // }
}
int get_der(t_vars *data,int i)
{
if ( data->rays[i].h_inter == 0) // vertical intersection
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
void put_fov(t_vars *data)
{
    double fov = 60.0 * (M_PI / 180.0);
    int rays_count = data->info_map.line_len*32;
    if (rays_count <= 0)
        return;
    double start = normalize_angle(data->agl_p - fov / 2.0);
    double step = fov / (double)rays_count;
		for (int i = 0; i < rays_count; i++)
    {
        data->rays[i].angle = normalize_angle(start + i * step);
        draw_player_direction_line(data, i, data->rays[i].angle);
        double prepdist = data->rays[i].distance * cos(data->rays[i].angle - data->agl_p);
        double projplane = (data->info_map.line_len * 32) / (2 * tan(fov / 2));
        double wallheight = (32/prepdist) * projplane;
        int wallhstrip = (int)wallheight;
        // printf("%d\n",wallhstrip);
        int walltop = ((data->info_map.num_lines*32) / 2) - wallhstrip/2;
        if(walltop < 0)
            walltop = 0; 
        int wallbot = ((data->info_map.num_lines*32) / 2) + wallhstrip/2;
        if(wallbot > data->info_map.num_lines*32)
            wallbot = data->info_map.num_lines*32;
			data->rays[i].dir = get_der(data,i);
        data->img_text = &data->img_arr[data->rays[i].dir];
		double hit_x = data->player_x + data->rays[i].distance * cos(data->rays[i].angle);
		double hit_y = data->player_y + data->rays[i].distance * sin(data->rays[i].angle);
		double wall_x;
        if (data->rays[i].dir == EAST || data->rays[i].dir == WEST)
            wall_x = fmod(hit_y, 32) / 32.0;
        else
            wall_x = fmod(hit_x, 32) / 32.0;
        int tex_x = (int)(wall_x * data->img_text->w);
        int tex_y;
        double step_tex = (data->img_text->h) / wallheight;
        double  data_text_pos = 0.0;
        data_text_pos = (walltop - (data->info_map.num_lines * 32) / 2 + wallheight / 2) * step_tex;
        for(int y = walltop ; y < wallbot;y++)
        {
            tex_y =(int)data_text_pos;
            data_text_pos += step_tex ;
            char *pos = data->img_text->img_ptr + (tex_y * data->img_text->size_len) + (tex_x *( data->img_text->bits_per_pixel / 8));
            int color = *(unsigned int *)pos; // assuming RGBA or ARGB 32 bits
            put_pixel_to_image(i, y, color, data);
        }

    }
}

void	draw_player(int x, int y, t_vars *data)
{
	for (int  i = -10; i < 10 ; i++)
	{
		for (int j = -10; j < 10; j++)
		{
		if (pow(i, 2) + pow(j, 2) <= pow(10,2))
			put_pixel_to_image(j + data->player_x,i + data->player_y,0xFF0000,data);
		}
	}
	
}



void draw_floor_cieling(t_vars *data)
{
	for (int  i = 0; i < (data->info_map.num_lines)*32/2 ; i++)
	{
		for (int j = 0; j < (data->info_map.line_len)*32 ; j++)
		{
			put_pixel_to_image(j,i,0x0000FF,data);
		}
	}
	
	for (int  i = (data->info_map.num_lines)*32/2 ; i < (data->info_map.num_lines)*32 ; i++)
	{
		for (int j = 0; j < (data->info_map.line_len)*32 ; j++)
		{
			put_pixel_to_image(j,i,0xFF00FF,data);
		}
	}
	
}
void clean_image(t_vars *data)
{
	for (int  i = 0; i < (data->info_map.num_lines)*32 ; i++)
	{
		for (int j = 0; j < (data->info_map.line_len)*32 ; j++)
		{
			put_pixel_to_image(j,i,0,data);
		}
	}
	
}

void draw_wall(int x,int y,t_vars *data)
{
	for (int  i = x ; i < x +31 ; i++)
	{
        
		for (int j = y; j < y+31; j++)
		{
			put_pixel_to_image(j ,i,0xFFFFFF,data);
		}
	}
    
}

void draw_walls(t_vars *data)
{
	int i=0,j;

	while(data->map[i])
	{
		j = 0;
		while (data->map[i][j])
		{
            
			if(data->map[i][j] == '1')
				draw_wall(i*32,j*32,data);
			j++;
		}
		i++;
	}
}

int hook(int keycode, t_vars *data)	
{
   
	clean_image(data);
	ft_move(keycode, data);
	// draw_walls(data);
	// draw_player(data->player_x, data->player_y,data);
   draw_floor_cieling(data);
	put_fov(data);
	mlx_put_image_to_window(data->mlx,data->win,data->img.img,0,0);

	// double i = 0;
	// double j;
	// mlx_clear_window(data->mlx, data->win);
	// int w, h;
	// put_walls(data);
	// put_fov(data);
	// mlx_put_image_to_window(data->mlx, data->win, data->sprite, (data->player_x - 0.5) * 32, (data->player_y - 0.5) * 32);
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

	memset(&vars, 0, sizeof(t_vars));
	if (c != 2)
	{
		return (1);
	}
	if ( !parser(v[1], &vars))
	{
		// free_mxf(&vars);
		if (!ft_strncmp(strerror(errno), "No such process", 50))
			printf("hell");
		else
			perror("Error\n");
		return (1);
	}
	init_vars(&vars);
	    vars.img_arr[NORTH].img = mlx_xpm_file_to_image(vars.mlx, "wall.xpm",
        &vars.img_arr[NORTH].w, &vars.img_arr[NORTH].h);
    vars.img_arr[NORTH].img_ptr = mlx_get_data_addr(vars.img_arr[NORTH].img,
        &vars.img_arr[NORTH].bits_per_pixel,
        &vars.img_arr[NORTH].size_len,
        &vars.img_arr[NORTH].endianess);

    vars.img_arr[EAST].img = mlx_xpm_file_to_image(vars.mlx, "wall.xpm",
        &vars.img_arr[EAST].w, &vars.img_arr[EAST].h);
    vars.img_arr[EAST].img_ptr = mlx_get_data_addr(vars.img_arr[EAST].img,
        &vars.img_arr[EAST].bits_per_pixel,
        &vars.img_arr[EAST].size_len,
        &vars.img_arr[EAST].endianess);

    vars.img_arr[SOUTH].img = mlx_xpm_file_to_image(vars.mlx, "wall.xpm",
        &vars.img_arr[SOUTH].w, &vars.img_arr[SOUTH].h);
    vars.img_arr[SOUTH].img_ptr = mlx_get_data_addr(vars.img_arr[SOUTH].img,
        &vars.img_arr[SOUTH].bits_per_pixel,
        &vars.img_arr[SOUTH].size_len,
        &vars.img_arr[SOUTH].endianess);

    vars.img_arr[WEST].img = mlx_xpm_file_to_image(vars.mlx, "wall.xpm",
        &vars.img_arr[WEST].w, &vars.img_arr[WEST].h);
    vars.img_arr[WEST].img_ptr = mlx_get_data_addr(vars.img_arr[WEST].img,
        &vars.img_arr[WEST].bits_per_pixel,
        &vars.img_arr[WEST].size_len,
        &vars.img_arr[WEST].endianess);
	draw_player(vars.player_x, vars.player_y,&vars);
	draw_walls(&vars);
     
	mlx_put_image_to_window(vars.mlx,vars.win,vars.img.img,0,0);
	mlx_hook(vars.win, 2, 0, hook, &vars);
	mlx_hook(vars.win, 17, 0, ft_close, &vars);
	// mlx_loop_hook(vars.mlx, render, &vars);
	mlx_loop(vars.mlx);
}

