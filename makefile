NAME    = fractol

CC      = cc
CFLAGS  = -Wall -Wextra -Werror

SRC_DIR = src
MLX_DIR = minilibx-linux

SRCS    = $(SRC_DIR)/main.c \
          $(SRC_DIR)/init.c \
          $(SRC_DIR)/render.c \
          $(SRC_DIR)/events.c \
          $(SRC_DIR)/utils.c \
          $(SRC_DIR)/fractals.c 
		  
OBJS    = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS) $(MLX_DIR)/libmlx.a
	$(CC) $(CFLAGS) $(OBJS) -L$(MLX_DIR) -lmlx -L/usr/lib -lXext -lX11 -lm -lbsd -o $(NAME)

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
