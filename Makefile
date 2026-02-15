##
## EPITECH PROJECT, 2026
## arcade
## File description:
## Makefile wrapper for CMake
##

BUILD_DIR	=	build

all:
	@mkdir -p $(BUILD_DIR)
	@cmake -S . -B $(BUILD_DIR) -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=Release --log-level=ERROR
	@cmake --build $(BUILD_DIR)

clean:
	@cmake --build $(BUILD_DIR) --target clean 2>/dev/null || true

fclean: clean
	@rm -rf $(BUILD_DIR)
	@rm -f arcade
	@rm -f lib/*.so lib/*.dylib

re: fclean all

.PHONY: all clean fclean re
