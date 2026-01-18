CC = cc
CFLAGS = -Wall -Wextra -Werror

SRC_DIR = src
MLX_DIR = minilibx-linux

SRCS = window.c

OBJS = $(SRC:.c =.o)
NAME = fractol

all: $(NAME)

$(NAME): $(OBJS) $(MLX_DIR)/libmlx.a
		$(CC) $(CFLAGS) $(SRCS) $(OBJS) -L$(MLX_DIR) -lmlx -L/usr/lib -lXext -lX11 -lm -lbsd -o $(NAME)

$(MLX_DIR)/libmlx.a:
	$(MAKE) -C $(MLX_DIR)

$(SRC_DIR)/%.o: $(SRC_DIR)/%.c fractol.h
	$(CC) $(CFLAGS) -I. -I$(MLX_DIR) -c $< -o $@

clean:
	rm -f $(OBJS)
	$(MAKE) -C $(MLX_DIR) clean || true

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re