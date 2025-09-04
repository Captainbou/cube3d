#include "../include/cub3d.h"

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

int mouse_mouvement(int x,int y,t_vars *data)
{
    static int f;
    if(x == data->mouse_pos && f == 0)
        data->agl_p += 0.02;
    else if(x == data->mouse_pos && f == 1)
        data->agl_p -= 0.02;
    else if(abs(x - data->mouse_pos ) < 7)
        return(0);
    if( x > data->mouse_pos)
        data->agl_p += 0.02;
    else if (x < data->mouse_pos)
        data->agl_p -= 0.02;
    data->mouse_pos = x;
    if(x > WIDTH/2)
        f = 0;
    else
        f = 1;
    printf("%d ,, %d \n", x ,y);
    return(0);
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
	mlx_hook(vars.win, 6,(1L<<17), mouse_mouvement, &vars);
    // mlx_hook(vars.win,8,0,mouse_mouvement,&vars);
	mlx_hook(vars.win, 2, 0, key_press, &vars);
	mlx_hook(vars.win, 17, 0, ft_close, &vars);
	mlx_loop_hook(vars.mlx, hook, &vars);
	mlx_loop(vars.mlx);
}