CC = gcc
CFLAGS = -Werror -Wextra -Wall -std=c11
DLL = -lcheck -lsubunit -lm
COVERAGE_FLAGS = --coverage
CLANG_FORMAT_CONFIG = ../materials/linters/.clang-format
TARGET = main

PATH_TEST = test/

SRC = $(wildcard *.c)
OBJ = $(patsubst %.c, %.o, $(SRC))
OBJ_COV = $(patsubst %.c, %_cov.o, $(SRC))

SRC_TEST = $(wildcard $(PATH_TEST)*.c)
OBJ_TEST = $(patsubst %.c, %.o, $(SRC_TEST))


all : clean s21_matrix.a test gcov_report

s21_matrix.a : $(OBJ)
	ar rcs s21_matrix.a $(OBJ)

s21_matrix_cov.a: $(OBJ_COV)
	ar rcs s21_matrix_cov.a $(OBJ_COV)

gcov_report: s21_matrix_cov.a $(OBJ_TEST)
	@$(CC) $(COVERAGE_FLAGS) $(OBJ_TEST) -L. -l:s21_matrix_cov.a $(DLL) -o $(TARGET)
	@./$(TARGET)
	lcov -t "$(TARGET)" -o $(TARGET).info -c -d .
	genhtml -o report $(TARGET).info

test: s21_matrix.a $(OBJ_TEST)
	@$(CC) $(OBJ_TEST) -L. -l:s21_matrix.a $(DLL) -o $(TARGET)
	@./$(TARGET)

%.o : %.c
	$(CC) $(CFLAGS) -c $< -o $@ 

%_cov.o: %.c
	@$(CC) $(CFLAGS) $(COVERAGE_FLAGS) -c $< -o $@

clean :
	rm -rf *.o *.gcno *.gcda $(TARGET) *.a report *.info
	rm -rf $(PATH_TEST)*.o $(PATH_TEST)*.gcda $(PATH_TEST)*.gcno 

rebuild: clean all
format :
	clang-format -i -style=file:$(CLANG_FORMAT_CONFIG) *.c *.h $(PATH_TEST)*.c $(PATH_TEST)*.h

check_format :
	clang-format -n -style=file:$(CLANG_FORMAT_CONFIG) *.c *.h $(PATH_TEST)*.c $(PATH_TEST)*.h

valgrind:
	valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(TARGET)
	