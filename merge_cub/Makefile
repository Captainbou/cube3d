NAME=cub

LSRC=libft/ft_atoi.c \
       libft/ft_bzero.c \
       libft/ft_calloc.c \
       libft/ft_memcpy.c \
       libft/ft_memset.c \
       libft/ft_split.c \
       libft/ft_strncmp.c \
       libft/ft_strrchr.c \
       libft/ft_substr.c \
       libft/get_next_line.c \
       libft/get_next_line_utils.c
SRC= main.c \
     parsing/parsing.c \
     parsing/parsing_help1.c \
     parsing/parsing_help2.c \
     parsing/utils.c \
     ft_malloc/ft_malloc.c
     

LOBJ=$(LSRC:.c=.o)

OBJ=$(SRC:.c=.o)

CC=cc

FLAGS= -fsanitize=address -g #-Wall -Werror -Wextra -Wall


%.o : %.c include/cub3d.h
	$(CC) $(FLAGS) -c $< -o $@

all: $(NAME)

$(NAME): $(OBJ) $(LOBJ)
	$(CC) $(FLAGS) $(OBJ) $(LOBJ)  -lmlx -framework openGL -framework AppKit -o $(NAME)

clean:
	rm -f $(OBJ) $(LOBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all
