NAME = libasm.a
SRCS = ft_strlen.s ft_strcpy.s ft_strcmp.s ft_write.s ft_read.s ft_strdup.s
OBJ_DIR = .obj
NASM = nasm -f elf64

#
OBJ = $(addprefix $(OBJ_DIR)/, $(SRCS:.s=.o))

all: $(NAME)
$(NAME): $(OBJ)
	ar rcs $(NAME) $(OBJ)

$(OBJ_DIR)/%.o: %.s
	@mkdir -p $(dir $@)
	$(NASM)  $< -o $@
# Clean Object Files
clean:
	rm -f $(OBJ)

# Clean Object Files and Executable
fclean: clean
	rm -f $(NAME)
	rm -rf $(OBJ_DIR)


re: fclean all
