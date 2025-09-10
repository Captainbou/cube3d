#include "../include/cub3d.h"

int move_player(t_vars *d, double angle)
{
	double nx;
	double ny;
    int tx;
    int ty;

    nx = d->player_x + cos(angle) * SPEED;
    ny = d->player_y + sin(angle) * SPEED;
    if(cos(angle) > 0)
        tx = (int)((nx + 5)/ TILE);
    else
        tx = (int)((nx - 5)/ TILE);
    if(sin(angle) > 0)
        ty = (int)((ny + 5)/ TILE);
    else
        ty = (int)((ny - 5)/ TILE);
	if (tx > 0 && tx < d->game->x && ty > 0 && ty < d->game->y && d->map[(int)d->player_y/TILE][tx] != '1' 
        && d->map[(int)d->player_y/TILE][tx] != ' ' && d->map[ty][(int)d->player_x/TILE] != '1' 
        && d->map[ty][(int)d->player_x/TILE] != ' '
        && d->map[ty][tx] != 'D')
	{
		d->player_x = nx;
		d->player_y = ny;
	}
	return (0);
}


int key_rel(int key ,t_vars *vars)
{
    if (key == 49)
        vars->keys.space = 0;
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

void break_wall(t_vars *game)
{

    double dir_x = cos(game->agl_p);
    double dir_y = sin(game->agl_p);
    if(game->map[(int)game->player_y/32][(int)game->player_x/32] == 'O')
        return;
    int dx = (int)(game->player_x + dir_x * 10);
    int dy = (int)(game->player_y + dir_y * 10);

    int map_x = dx / 32;
    int map_y = dy / 32;

    if (map_y < 0 || map_x < 0)
        return;

    if (game->map[map_y][map_x] == 'D')
        game->map[map_y][map_x] = 'O';
    else if (game->map[map_y][map_x] == 'O')
        game->map[map_y][map_x] = 'D';
    // else if (game->map[map_y][map_x] == 'O' && map_y != (int)game->player_y/32 && map_x != (int)game->player_x/32 )
    //     game->map[map_y][map_x] = 'D';
}


int key_press(int key ,t_vars *vars)
{
	if (key == 53) 
        ft_close(vars);
    if (key == 14)
        break_wall(vars);
    
    if (key == 49)
        vars->keys.space = 1;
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