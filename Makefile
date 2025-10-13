# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mez-zahi <mez-zahi@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/09/16 11:19:28 by mez-zahi          #+#    #+#              #
#    Updated: 2025/09/26 12:13:48 by mez-zahi         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #


CC = cc
CFLAGS = -Wall -Wextra -Werror

#======================== EXECUTABLES =========================#
NAME = cub3D
NAME_BONUS = cub3D_bonus

#======================== DOSSIERS =========================#
MLX_PATH = ./MLX42

MANDATORY = Mandatory
BONUS = bonus
UTILS = utils
LIBFT_UTILS = src/libft_utils/
PARSE_PATH = src/parsing/
UTILS_PARSE = src/parsing/utils/

#======================== HEADERS =========================#
HEADERS = $(MANDATORY)/src/include/cub3D.h
HEADERS_BONUS = $(BONUS)/src/include/cub3D_bonus.h

#======================== SOURCES =========================#
SRCS =  $(MANDATORY)/src/main.c \
        $(MANDATORY)/src/init_game/init_game_1.c \
        $(MANDATORY)/src/init_game/init_game_2.c \
        $(MANDATORY)/src/init_game/init_game_hook.c \
        $(MANDATORY)/src/init_game/init_game_loop.c \
        $(MANDATORY)/src/init_game/int_game_utils_1.c \
        $(MANDATORY)/src/update_and_render/generate_3D.c \
        $(MANDATORY)/src/update_and_render/castrays.c \
        $(MANDATORY)/src/update_and_render/calcul_rays.c \
        $(MANDATORY)/src/libft_utils/ft_strlen.c \
        $(MANDATORY)/src/handle_textures/init_textures.c \
        $(MANDATORY)/src/handle_textures/draw_textures.c \
        $(MANDATORY)/$(LIBFT_UTILS)ft_malloc.c \
        $(MANDATORY)/$(LIBFT_UTILS)ft_strdup.c \
        $(MANDATORY)/$(LIBFT_UTILS)ft_strtrim.c \
        $(MANDATORY)/$(LIBFT_UTILS)ft_strncmp.c \
        $(MANDATORY)/$(LIBFT_UTILS)ft_strchr.c \
        $(MANDATORY)/$(LIBFT_UTILS)ft_strjoin.c \
        $(MANDATORY)/$(LIBFT_UTILS)ft_atoi.c \
        $(MANDATORY)/$(LIBFT_UTILS)ft_split.c \
        $(MANDATORY)/$(LIBFT_UTILS)ft_putstr_fd.c \
        $(MANDATORY)/$(LIBFT_UTILS)ft_free.c \
        $(MANDATORY)/$(LIBFT_UTILS)ft_strcpy.c \
        $(MANDATORY)/$(PARSE_PATH)parsing.c \
        $(MANDATORY)/$(PARSE_PATH)parse_textures.c \
        $(MANDATORY)/$(PARSE_PATH)parse_colors.c \
        $(MANDATORY)/$(PARSE_PATH)read_cub_file.c \
        $(MANDATORY)/$(PARSE_PATH)parse_map.c \
        $(MANDATORY)/$(PARSE_PATH)check_walls.c \
        $(MANDATORY)/$(UTILS_PARSE)get_next_line.c \
        $(MANDATORY)/$(UTILS_PARSE)type_line.c \
        $(MANDATORY)/$(UTILS_PARSE)free.c \
        $(MANDATORY)/$(UTILS_PARSE)utils.c \

OBJ = $(SRCS:.c=.o)

SRCS_BONUS =  $(BONUS)/src/main_bonus.c \
		$(BONUS)/src/init_game/init_game_1_bonus.c \
		$(BONUS)/src/init_game/init_game_2_bonus.c \
		$(BONUS)/src/init_game/init_game_3_bonus.c \
		$(BONUS)/src/init_game/init_game_hook_bonus.c\
		$(BONUS)/src/init_game/init_game_loop_bonus.c \
		$(BONUS)/src/init_game/int_game_utils_bonus.c \
		$(BONUS)/src/init_game/handle_door_hook_bonus.c \
		$(BONUS)/src/init_game/minimap_bonus_1.c   \
		$(BONUS)/src/init_game/minimap_bonus_2.c   \
		$(BONUS)/src/init_game/minimap_bonus_3.c   \
		$(BONUS)/src/init_game/door_states_bonus.c   \
		$(BONUS)/src/render_2d/render_2d_bonus.c \
		$(BONUS)/src/render_2d/generate_3D_bonus.c \
		$(BONUS)/src/update_and_render/castrays_bonus.c \
		$(BONUS)/src/update_and_render/calcul_horz_rays_bonus.c \
		$(BONUS)/src/update_and_render/calcul_vert_rays_bonus.c \
		$(BONUS)/src/libft_utils/ft_strlen_bonus.c \
		$(BONUS)/$(LIBFT_UTILS)ft_malloc_bonus.c \
		$(BONUS)/$(LIBFT_UTILS)ft_strdup_bonus.c \
		$(BONUS)/$(LIBFT_UTILS)ft_strtrim_bonus.c \
		$(BONUS)/$(LIBFT_UTILS)ft_strncmp_bonus.c \
		$(BONUS)/$(LIBFT_UTILS)ft_strchr_bonus.c \
		$(BONUS)/$(LIBFT_UTILS)ft_strjoin_bonus.c \
		$(BONUS)/$(LIBFT_UTILS)ft_atoi_bonus.c \
		$(BONUS)/$(LIBFT_UTILS)ft_itoa_bonus.c \
		$(BONUS)/$(LIBFT_UTILS)ft_split_bonus.c \
		$(BONUS)/$(LIBFT_UTILS)ft_putstr_fd_bonus.c \
		$(BONUS)/$(LIBFT_UTILS)ft_free_bonus.c \
		$(BONUS)/$(LIBFT_UTILS)ft_strcpy_bonus.c \
		$(BONUS)/$(PARSE_PATH)parsing_bonus.c \
		$(BONUS)/$(PARSE_PATH)parse_textures_bonus.c \
		$(BONUS)/$(PARSE_PATH)parse_colors_bonus.c \
		$(BONUS)/$(PARSE_PATH)read_cub_file_bonus.c \
		$(BONUS)/$(PARSE_PATH)parse_map_bonus.c \
		$(BONUS)/$(PARSE_PATH)check_walls_bonus.c \
		$(BONUS)/$(PARSE_PATH)check_doors_1_bonus.c \
		$(BONUS)/$(UTILS_PARSE)get_next_line_bonus.c \
		$(BONUS)/$(UTILS_PARSE)type_line_bonus.c \
		$(BONUS)/$(UTILS_PARSE)free_bonus.c \
		$(BONUS)/$(UTILS_PARSE)utils_bonus.c \
		$(BONUS)/src/handle_textures/init_textures_bonus.c \
        $(BONUS)/src/handle_textures/draw_textures_bonus.c \

# Objects bonus
B_OBJ = $(SRCS_BONUS:.c=.o)

MLX_FLAGS = -framework OpenGL -framework AppKit

#======================== COMMANDES =========================#
all: MLX $(NAME)

bonus: MLX $(NAME_BONUS)

MLX:
	@echo "Building MLX42..."
	@cmake -S $(MLX_PATH) -B $(MLX_PATH)/build -Wno-dev > /dev/null 2>&1
	@cmake --build $(MLX_PATH)/build -j4 > /dev/null 2>&1
	@echo "MLX42 build complete."

$(NAME): $(OBJ) $(MLX_PATH)/build/libmlx42.a
	$(CC) $(CFLAGS) $(MLX_FLAGS) $(MLX_PATH)/build/libmlx42.a -I $(MANDATORY)/src/include -lglfw -L"$(shell brew --prefix glfw)/lib" $(OBJ) -o $(NAME)

$(NAME_BONUS): $(B_OBJ) $(MLX_PATH)/build/libmlx42.a
	$(CC) $(CFLAGS) $(MLX_FLAGS) $(MLX_PATH)/build/libmlx42.a -I $(BONUS)/src/include -lglfw -L"$(shell brew --prefix glfw)/lib" $(B_OBJ) -o $(NAME_BONUS)

# Headers comme dependances pour tous les .o
$(MANDATORY)/%.o: $(MANDATORY)/%.c $(HEADERS)
	$(CC) $(CFLAGS) -I $(MANDATORY)/src/include -c $< -o $@

$(BONUS)/%_bonus.o: $(BONUS)/%_bonus.c $(HEADERS_BONUS)
	$(CC) $(CFLAGS) -I $(BONUS)/src/include -c $< -o $@

# Force la recompilation si les headers changent
$(OBJ): $(HEADERS)
$(B_OBJ): $(HEADERS_BONUS)

clean:
	rm -f $(OBJ) $(B_OBJ)

fclean: clean
	rm -f $(NAME) $(NAME_BONUS)
	rm -rf $(MLX_PATH)/build

re: fclean all

.PHONY: all clean fclean re bonus MLX rebuild rebuild-bonus
