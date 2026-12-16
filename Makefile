NAME        = push_swap
CC          = cc
CFLAGS      = -Wall -Wextra -Werror

LIBFT_DIR   = libft
LIBFT       = $(LIBFT_DIR)/libft.a

HEADERS     = push_swap.h $(LIBFT_DIR)/libft.h

SRCS        = main.c \
              parsing.c \
              parsing_utils.c \
              disorder.c \
              stack_utils.c \
              sort_simple.c \
              sort_medium.c \
              sort_adaptive.c \
              sort_complex.c \
              complex_utils.c \
              medium_utils.c \
              ops_primitives.c \
              ops_swap_push.c \
              ops_rotate.c \
              ops_reverse_rotate.c \
              bench.c \
              bench_utils.c
OBJS        = $(SRCS:.c=.o)

all: $(NAME)

$(LIBFT):
	make -C $(LIBFT_DIR)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	make -C $(LIBFT_DIR) clean
	rm -f $(OBJS)

fclean: clean
	make -C $(LIBFT_DIR) fclean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re