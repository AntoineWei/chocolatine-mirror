CC		=	clang
CPPFLAGS	=	-Iinclude
CFLAGS		=	-Wall -Wextra
GCOV		?=	llvm-cov gcov

NAME		=	infinite_calc
TESTS		=	unit_tests

SRC		=	src/bignom.c src/eval.c
MAIN		=	src/main.c
TESTS_SRC	=	tests/test_bignum.c

all: $(NAME)

$(NAME): $(SRC) $(MAIN)
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ $^

tests_run: $(SRC) $(TESTS_SRC)
	$(CC) $(CPPFLAGS) $(CFLAGS) --coverage -o $(TESTS) $^ -lcriterion
	./$(TESTS)

coverage:
	gcovr --gcov-executable "$(GCOV)" --exclude tests/

lint:
	clang-tidy $(SRC) $(MAIN) -- $(CPPFLAGS)

clean:
	$(RM) *.gcda *.gcno

fclean: clean
	$(RM) $(NAME) $(TESTS)

re: fclean all

.PHONY: all tests_run coverage lint clean fclean re
