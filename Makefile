##
## EPITECH PROJECT, 2024
## nanotekspice
## File description:
## Makefile
##

# Compiler and flags
CXX			= g++
CXXFLAGS	= -std=c++20 -Wall -Wextra -Werror -I./include
TESTFLAGS	= -std=c++20 -Wall -Wextra -I./include

# Criterion flags
CRITERION_CFLAGS = $(shell pkg-config --cflags criterion 2>/dev/null || echo "-I/usr/local/include")
CRITERION_LIBS   = $(shell pkg-config --libs criterion 2>/dev/null || echo "-lcriterion")

# Directories
SRC_DIR		= src
OBJ_DIR		= obj
TEST_DIR	= tests
INC_DIR		= include

# Source files
SRC			= $(SRC_DIR)/Factory.cpp \
			  $(SRC_DIR)/Circuit.cpp \
			  $(SRC_DIR)/Parser.cpp \
			  $(SRC_DIR)/ConfigParser.cpp \
			  $(SRC_DIR)/ParserUtils.cpp \
			  $(SRC_DIR)/main.cpp

# Object files
OBJ			= $(SRC:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)
OBJ_NO_MAIN	= $(filter-out $(OBJ_DIR)/main.o, $(OBJ))

# Binary name
NAME		= nanotekspice

# Test binary
TEST_NAME	= unit_tests

# Colors
GREEN		= \033[0;32m
BLUE		= \033[0;34m
YELLOW		= \033[0;33m
RED			= \033[0;31m
RESET		= \033[0m

# Rules
all: $(NAME)

$(NAME): $(OBJ)
	@$(CXX) $(CXXFLAGS) -o $(NAME) $(OBJ)
	@echo "$(GREEN)✓ $(NAME) compiled successfully!$(RESET)"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	@$(CXX) $(CXXFLAGS) -c $< -o $@
	@echo "$(BLUE)→ Compiled: $<$(RESET)"

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

# Tests (SANS -Werror pour éviter les warnings de Criterion)
tests_run: $(TEST_NAME)
	@./$(TEST_NAME) --verbose

$(TEST_NAME): $(OBJ_NO_MAIN)
	@$(CXX) $(TESTFLAGS) $(CRITERION_CFLAGS) -o $(TEST_NAME) \
		$(TEST_DIR)/criterion_tests.cpp $(OBJ_NO_MAIN) $(CRITERION_LIBS)
	@echo "$(GREEN)✓ $(TEST_NAME) compiled successfully!$(RESET)"

# Clean
clean:
	@rm -rf $(OBJ_DIR)
	@echo "$(YELLOW)✓ Object files cleaned$(RESET)"

fclean: clean
	@rm -f $(NAME) $(TEST_NAME)
	@echo "$(YELLOW)✓ Binaries cleaned$(RESET)"

re: fclean all

# Debug
debug: CXXFLAGS += -g3 -DDEBUG
debug: re
	@echo "$(BLUE)✓ Debug build complete$(RESET)"

# Run
run: $(NAME)
	@./$(NAME)

# Help
help:
	@echo "$(BLUE)NanoTekSpice Makefile$(RESET)"
	@echo ""
	@echo "$(GREEN)Available targets:$(RESET)"
	@echo "  $(YELLOW)all$(RESET)        - Compile the project"
	@echo "  $(YELLOW)clean$(RESET)      - Remove object files"
	@echo "  $(YELLOW)fclean$(RESET)     - Remove all generated files"
	@echo "  $(YELLOW)re$(RESET)         - Recompile the project"
	@echo "  $(YELLOW)tests_run$(RESET)  - Compile and run unit tests"
	@echo "  $(YELLOW)debug$(RESET)      - Compile with debug symbols"
	@echo "  $(YELLOW)run$(RESET)        - Run the program"
	@echo "  $(YELLOW)help$(RESET)       - Display this help"

.PHONY: all clean fclean re tests_run debug run help