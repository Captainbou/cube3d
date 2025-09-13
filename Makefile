NAME=cub3D
NB=cub3D_bonus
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
       utils/get_next_line_utils.c \
	   utils/ft_malloc.c
SRC= mandatory/excution/cub.c mandatory/excution/inti.c mandatory/excution/mouvement.c mandatory/excution/ray_data.c mandatory/excution/utils.c \
     mandatory/parsing/parsing.c \
     mandatory/parsing/parsing_help1.c \
     mandatory/parsing/parsing_help2.c \
     mandatory/parsing/utils.c \
     

SRCB= bonus/excution_bonus/cub_bonus.c bonus/excution_bonus/inti_bonus.c bonus/excution_bonus/mouvement_bonus.c bonus/excution_bonus/ray_data_bonus.c bonus/excution_bonus/utils_bonus.c \
     bonus/parsing_bonus/parsing_bonus.c \
     bonus/parsing_bonus/parsing_help1_bonus.c \
     bonus/parsing_bonus/parsing_help2_bonus.c \
     bonus/parsing_bonus/utils_bonus.c \
	 bonus/excution_bonus/helper_bonus.c
     

LOBJ=$(LSRC:.c=.o)

OBJ=$(SRC:.c=.o)
OBJB=$(SRCB:.c=.o)

CC=cc

FLAGS= -Wall -Werror -Wextra 


utils/%.o : utils/%.c mandatory/include/cub3d.h
	$(CC) $(FLAGS) -c $< -o $@
mandatory/%.o : mandatory/%.c mandatory/include/cub3d.h
	$(CC) $(FLAGS) -c $< -o $@

bonus/%.o : bonus/%.c bonus/include_bonus/cub3d_bonus.h
	$(CC) $(FLAGS) -c $< -o $@

all: $(NAME)

$(NAME): $(OBJ) $(LOBJ)
	$(CC) $(FLAGS) $(OBJ) $(LOBJ)  -lmlx -framework openGL -framework AppKit -o $(NAME)

$(NB): $(OBJB) $(LOBJ)
	$(CC) $(FLAGS) $(OBJB) $(LOBJ)  -lmlx -framework openGL -framework AppKit -o $(NB)

clean:
	rm -f $(OBJ) $(OBJB) $(LOBJ)

fclean: clean
	rm -f $(NAME) $(NB)

bonus: $(NB)

re: fclean all
