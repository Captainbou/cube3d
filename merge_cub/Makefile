NAME=cub

LSRC=utils/ft_atoi.c \
       utils/ft_bzero.c \
       utils/ft_calloc.c \
       utils/ft_memcpy.c \
       utils/ft_memset.c \
       utils/ft_split.c \
       utils/ft_strncmp.c \
       utils/ft_strrchr.c \
       utils/ft_substr.c \
       utils/get_next_line.c \
       utils/get_next_line_utils.c
SRC= excution/cub.c excution/inti.c excution/mouvement.c excution/ray_data.c excution/utils.c \
     parsing/parsing.c \
     parsing/parsing_help1.c \
     parsing/parsing_help2.c \
     parsing/utils.c \
     ft_malloc/ft_malloc.c
     

LOBJ=$(LSRC:.c=.o)

OBJ=$(SRC:.c=.o)

CC=cc

FLAGS= #-fsanitize=address -g #-Wall -Werror -Wextra -Wall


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
