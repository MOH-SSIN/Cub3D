/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mez-zahi <mez-zahi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 10:28:31 by mez-zahi          #+#    #+#             */
/*   Updated: 2025/09/26 12:11:12 by mez-zahi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_BONUS_H
# define CUB3D_BONUS_H

# include ".MLX42.h"
# include <fcntl.h>
# include <limits.h>
# include <math.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>

# define INTERACTION_DISTANCE 20.0
# define FALSE 0
# define TRUE 1

# define PI 3.14159265
# define TWO_PI 6.28318530
# define ANGLE_PI 3.14159265
# define ANGLE_FULL 6.28318530
# define TILE_SIZE 10
# define PLAYER_MOVE_SPEED 2
# define PLAYER_TURN_RATE 0.04
# define RAY_TOTAL WIN_WIDTH

# define P_RAD 4
# define VIEW_RANGE 1.044

# define C_RED 0x00FF0000
# define C_GREEN 0x0000FF00
# define C_BLACK 0x00000000
# define C_WHITE 0x00FFFFFF
# define C_SAND 0x00CDAD93

# define FOV_ANGLE 1.0471975512

# define SCALE 0.5
# define SCALE_SIZE 20
# define MINIMAP_SCALE 75
# define WIN_WIDTH 900
# define WIN_HEIGHT 700

# define NORTH 4.71238898038
# define SOUTH 1.570
# define WEST PI
# define EAST 0

# define BACKGROUND_COLOR 0x1E1E1EFF
# define WALL_COLOR 0xE0E0E0FF
# define WALL_BORDER 0xB0B0B0FF
# define FLOOR_COLOR 0x2A2A2AFF

# define PLAYER_COLOR 0x00AEFFFF
# define PLAYER_DIRECTION 0x0088CCFF

# define RAY_VERTICAL 0xFF4444FF
# define RAY_HORIZONTAL 0x44FF44FF
# define HIT_POINT 0xFFDD44FF

# define SEMI_BLACK 0x00000080
# define SEMI_YELLOW 0xFFFF00A0
# define SEMI_GREY 0x808080AA
# define GREY 0x808080FF
# define WHITE 0xFFFFFFFF
# define BLACK 0x000000FF

# define MAX_FRAMES 180

# define HIT_WALL 1
# define HIT_DOOR 2
# define IMAGE_SPRITE 180

typedef struct s_map
{
	size_t			width;
	size_t			height;
	char			**layout;
}					t_map;

typedef struct s_index
{
	int				i;
	int				j;
}					t_index;

typedef struct s_circle
{
	int				x;
	int				y;
	int				radius;
	int				color;
}					t_circle;

typedef struct s_point
{
	double			x;
	double			y;
}					t_point;

typedef struct s_line
{
	t_point			p1;
	t_point			p2;
	int				color;
}					t_line;

typedef struct s_minimap
{
	t_point			start_p;
	t_point			player_p;
	t_point			pn;
	int				height;
	int				width;
	mlx_image_t		*img;
}					t_minimap;

enum
{
	AJOUTER,
	FREYI
};

typedef struct s_free
{
	void			*add;
	struct s_free	*next;
}					t_free;

typedef struct s_texture
{
	mlx_texture_t	*texture;
	mlx_image_t		*img;
	uint32_t		width;
	uint32_t		height;
}					t_texture;

typedef struct s_walls
{
	char			*north;
	char			*south;
	char			*west;
	char			*east;
	char			*door;
}					t_walls;

typedef struct s_colors
{
	int				floor;
	int				ceiling;
}					t_colors;

typedef struct s_map_game
{
	char			*filename;
	char			**map;
	char			**map_copy;
	char			*map_file;
	double			player_angle;
	int				p_x;
	int				p_y;
	t_walls			walls;
	t_colors		colors;
	int				player_direction;
	int				height;
	int				width;
}					t_map_game;

typedef struct s_player
{
	double			pos_x;
	double			pos_y;
	int				rotation_dir;
	int				move_dir;
	int				side_dir;
	double			angle;
	double			pitch;
	double			fov_radius;
	double			vertical_velocity;
	int				is_jumping;
	double			jump_height;
}					t_player;

typedef struct s_ray
{
	double			ray_angle;
	double			wall_hit_x;
	double			wall_hit_y;
	double			horz_wall_hit_x;
	double			horz_wall_hit_y;
	double			vert_wall_hit_x;
	double			vert_wall_hit_y;
	double			distance;
	int				was_hit_vertical;
	int				is_ray_facing_up;
	int				is_ray_facing_down;
	int				is_ray_facing_left;
	int				is_ray_facing_right;
	int				found_horz_wall_hit;
	int				found_vert_wall_hit;
	double			xintercept;
	double			yintercept;
	double			xstep;
	double			ystep;
	int				hit_type;
	int				horz_hit_type;
	int				vert_hit_type;
	uint32_t		color;
}					t_ray;

typedef struct s_texture_2
{
	mlx_image_t		*tp;
	int				fram;
	int				animt;
	mlx_texture_t	*s_sprite[IMAGE_SPRITE];
	int				mode;
}					t_texture_2;

typedef struct s_door
{
	int				x;
	int				y;
	int				is_open;
}					t_door;

typedef struct s_texinfo
{
	int				tex_x;
	double			tex_step;
	double			tex_pos;
	double			max_fog_distance;
	int				final_color;
}					t_texinfo;

typedef struct s_wall
{
	int				top;
	int				bottom;
	double			height;
	int				vertical_offset;
	int				jump_offset;
}					t_wall;

typedef struct s_data
{
	t_ray			ray[WIN_WIDTH];
	mlx_t			*w_mlx;
	mlx_image_t		*w_img;
	t_map_game		*map;
	t_player		player;
	t_texture		tex[5];
	t_texture_2		*texture;
	int				rows;
	int				cols;
	t_minimap		minimap;
	t_map			map_2;
	t_door			*doors;
	int				door_count;
	int				grid_door_x;
	int				grid_door_y;
}					t_data;

int					init_game(t_map_game *map);
void				key_hook(mlx_key_data_t keydata, void *param);
void				game_loop(void *data);
int					check_collision(t_data *data, double x, double y);
void				update_and_render(void *void_data);
void				move_player(t_data *data);
int					castallrays(t_data *data);
double				normaliz(double angle);
void				checkrayfacing(double rayangle, t_data *data, int strip_id);
void				horizontalray(t_data *data, double rayangle, int strip_id);
void				verticaltay(t_data *data, double rayangle, int strip_id);
void				dist_calculn(t_data *data, double rayangle, int strip_id);
bool				check_walls(double x, double y, t_data *cube);
int					is_wall(t_data *data, double x, double y);
int					is_door(t_data *data, double x, double y);
double				distance(double x1, double y1, double x2, double y2);
void				set_distance(t_data *data, double horz_hit_distance,
						double vert_hit_distance, int strip_id);
void				update_and_render_2d(void *void_data);
void				render_2d(t_data *data);
void				draw_map_2d(t_data *data);
void				draw_rays_2d(t_data *data);
void				draw_player_2d(t_data *data);
void				put_pixel(mlx_image_t *img, int x, int y, uint32_t color);

// textures
void				draw_textured_wall(t_data *data, int ray_index,
						double corrected_distance, t_wall wall);
uint32_t			apply_fog_to_color(uint32_t original_color, double distance,
						double max_distance);
void				handle_door_interaction(t_data *data);
void				generate_3d_projection(t_data *data);

//--------------- Parsing ----------------

void				error_exit(char *msg);
void				check_map(t_map_game *config);
int					is_texture_line(char *line);
int					is_color_line(char *line);
int					is_map_line(char *line);
char				*get_next_line(int fd);
void				ft_free_split(char **split);
void				read_cub_file(t_map_game *config);
void				parse_textures(char *textures_line, t_walls *textures);
void				parse_colors(char *line, t_colors *colors);
void				print_2d_array(char **array);
int					colors_done(t_colors *c);
int					textures_done(t_walls *t);
void				free_config(t_map_game *config);
void				parse_map(t_map_game *game);
int					validate_map_structure(t_map_game *game);
int					validate_spaces_unreachable(t_map_game *game);
int					flood_fill(t_map_game *game, int y, int x);
int					init_textures(t_data *data);
int					check_doors(t_map_game *game);
int					is_walkable_space(char c);
int					is_area_reachable_from_player(t_map_game *game,
						int target_y, int target_x);
void				init_doors(t_data *data);
void				move_mouse(double x_pos, double y_pos, void *arg);
void				init_vars(t_data *data);
mlx_texture_t		*ft_test(int i, t_data *data, int status, char *str);
void				load_sprite_textures(t_data *cube);
void				init_tmap_2(t_data *data);
void				toggle_door(t_data *data, int door_index);

// libft functions
char				*ft_strdup(const char *src);
char				*ft_strchr(const char *s, int c);
char				*ft_strjoin(char const *s1, char const *s2);
size_t				ft_strlen(const char *s);
int					ft_strncmp(const char *str1, const char *str2, size_t n);
char				*ft_strtrim(char const *s1, char const *set);
char				**ft_split(char const *s, char c);
int					ft_atoi(const char *str);
char				*ft_itoa(int n);
void				*ft_malloc(size_t size, int status);
void				ft_putstr_fd(const char *s, int fd);
char				*ft_strcpy(char *dest, const char *src);
void				ft_free(char **map);

void				free_textures(mlx_t *mlx, t_texture *tex, int count);
void				free_error(char *msg, t_data *data);
void				terminate_mlx(t_data *data);
void				image_to_window(t_data *data, mlx_image_t *img, int x,
						int y);

t_free				*add_new_free(void *rest);
void				add_fin_free(t_free **debut, t_free *new);
void				ft_free_all(t_free *debut);
void				ft_free_cub3d(t_data *data);

mlx_texture_t		*ft_test(int i, t_data *data, int status, char *str);
int					draw_minimap(t_data *data);
void				update_door_states(t_data *data);

t_line				new_line(t_point p1, t_point p2, int color);
t_point				new_point(double x, double y);
t_circle			new_circle(int x, int y, int radius, int color);
void				put_pixels_line(mlx_image_t *image, t_line line,
						double steps);
int					draw_circle_2(t_circle circle, mlx_image_t *image);
int					draw_line_2(t_line line, mlx_image_t *image);
int					border_minimap(mlx_image_t *img, t_circle c,
						size_t height, size_t width);
int					reset_minimap(mlx_image_t *img, t_circle c,
						size_t height, size_t width);
int					set_walls(t_data *data);
void				chek_eroor_load_sprit(t_data *data, void *chek);
#endif
