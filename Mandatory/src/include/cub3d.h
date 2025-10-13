/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mez-zahi <mez-zahi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 10:28:31 by mez-zahi          #+#    #+#             */
/*   Updated: 2025/09/25 18:35:59 by mez-zahi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H
# include ".MLX42.h"
# include <fcntl.h>
# include <limits.h>
# include <math.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>

# define FALSE 0
# define TRUE 1

# ifndef FOV_ANGLE
#  define FOV_ANGLE 1.0471975512
# endif

# define PI 3.14159265
# define TWO_PI 6.28318530
# define ANGLE_PI 3.14159265
# define ANGLE_FULL 6.28318530
# define TILE_SIZE 10
# define PLAYER_MOVE_SPEED 2
# define PLAYER_TURN_RATE 0.02
# define RAY_TOTAL WIN_WIDTH

# define MINIMAP_WIDTH 11
# define MINIMAP_HEIGHT 11
# define SCALE 0.5
# define SCALE_SIZE 20.4

# define P_RAD 4
# define VIEW_RANGE 1.044

# define C_RED 0x00FF0000
# define C_GREEN 0x0000FF00
# define C_BLACK 0x00000000
# define C_WHITE 0x00FFFFFF
# define C_SAND 0x00CDAD93

# define WIN_WIDTH 1000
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

# define MOHCINE_1 0xFF8A2BE2FF
# define MOHCINE_2 0xFFFF6347FF
# define MOHCINE_3 0xFF1E90FFFF
# define MOHCINE_4 0xFF8A2BE2FF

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
}					t_ray;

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
}					t_wall;

typedef struct s_data
{
	t_ray			ray[WIN_WIDTH];
	mlx_t			*w_mlx;
	mlx_image_t		*w_img;
	t_map_game		*map;
	t_player		player;
	t_texture		tex[4];
	int				rows;
	int				cols;
}					t_data;

int					init_game(t_map_game *map);
void				key_hook(mlx_key_data_t keydata, void *param);
void				game_loop(void *data);
int					check_collision(t_data *data, double x, double y);
void				move_player(t_data *data);
int					castallrays(t_data *data);

double				normaliz(double angle);
void				checkrayfacing(double rayangle, t_data *data, int strip_id);
void				horizontalray(t_data *data, double rayangle, int strip_id);
void				verticalray(t_data *data, double rayangle, int strip_id);
void				dist_calculn(t_data *data, double rayangle, int strip_id);
int					is_wall(t_data *data, double x, double y);
double				distance(double x1, double y1, double x2, double y2);
void				set_distance(t_data *data, double horz_hit_distance,
						double vert_hit_distance, int strip_id);

void				render_2d(t_data *data);
void				draw_map_2d(t_data *data);
void				draw_rays_2d(t_data *data);
void				draw_player_2d(t_data *data);
void				put_pixel(mlx_image_t *img, int x, int y, uint32_t color);
void				draw_textured_wall(t_data *data, int ray_index,
						double corrected_distance, t_wall wall);
void				generate_3d_projection(t_data *data);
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
uint32_t			apply_fog_to_color(uint32_t original_color, double distance,
						double max_distance);
// libft functions

char				*ft_strdup(const char *src);
char				*ft_strchr(const char *s, int c);
char				*ft_strjoin(char const *s1, char const *s2);
size_t				ft_strlen(const char *s);
int					ft_strncmp(const char *str1, const char *str2, size_t n);
char				*ft_strtrim(char const *s1, char const *set);
char				**ft_split(char const *s, char c);
int					ft_atoi(const char *str);
void				*ft_malloc(size_t size, int status);
void				ft_putstr_fd(const char *s, int fd);
char				*ft_strcpy(char *dest, const char *src);
void				ft_free(char **map);

void				terminate_mlx(t_data *data);
void				image_to_window(t_data *data, mlx_image_t *img, int x,
						int y);
void				ft_free_cub3d(t_data *data);
void				free_error(char *msg, t_data *data);
#endif
