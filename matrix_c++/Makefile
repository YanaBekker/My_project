CC = g++
CFLAGS = -Werror -Wextra -Wall -std=c++20
CFLAGS_COV = $(CFLAGS) --coverage
DLL = -lgtest -lgtest_main -lpthread
DLL_COV = $(DLL) -lgcov
CLANG_FORMAT_CONFIG = ../materials/linters/.clang-format
TARGET = main

PATH_TEST = test/
PATH_COV = coverage/

SRC = $(wildcard *.cpp)
OBJ = $(patsubst %.cpp, %.o, $(SRC))
OBJ_COV = $(patsubst %.cpp, %_cov.o, $(SRC))

SRC_TEST = $(wildcard $(PATH_TEST)*.cpp)
OBJ_TEST = $(patsubst %.cpp, %.o, $(SRC_TEST))
OBJ_TEST_COV = $(patsubst %.cpp, %_cov.o, $(SRC_TEST))

all : clean s21_matrix_oop.a test

s21_matrix_oop.a : $(OBJ)
	ar rcs s21_matrix_oop.a $(OBJ)

s21_matrix_oop_cov.a : $(OBJ_COV)
	ar rcs s21_matrix_oop_cov.a $(OBJ_COV)

test: s21_matrix_oop.a $(OBJ_TEST)
	@$(CC) $(OBJ_TEST) -L. -l:s21_matrix_oop.a $(DLL) -o $(TARGET)
	@./$(TARGET)

test_cov: s21_matrix_oop_cov.a $(OBJ_TEST_COV)
	@$(CC) $(OBJ_TEST_COV) -L. -l:s21_matrix_oop_cov.a $(DLL_COV) -o $(TARGET)_cov
	@./$(TARGET)_cov

gcov_report: clean_cov test_cov
	@mkdir -p $(PATH_COV)
	@lcov --ignore-errors mismatch -c -d . -o $(PATH_COV)coverage.info
	@lcov --ignore-errors mismatch -r $(PATH_COV)coverage.info "/usr/*" "*/test/*" -o $(PATH_COV)filtered_coverage.info
	@genhtml --ignore-errors mismatch $(PATH_COV)filtered_coverage.info -o $(PATH_COV)html
	@echo "Coverage report generated in $(PATH_COV)html/"

%.o : %.cpp
	$(CC) $(CFLAGS) -c $< -o $@

%_cov.o : %.cpp
	$(CC) $(CFLAGS_COV) -c $< -o $@

clean :
	rm -rf *.o $(TARGET) *.a
	rm -rf $(PATH_TEST)*.o
	rm -rf $(PATH_COV) $(TARGET)_cov
	rm -rf *.gcno *.gcda *.gcov
	rm -rf $(PATH_TEST)*.gcno $(PATH_TEST)*.gcda
	rm -rf $(PATH_COV)

rebuild: clean all

format :
	clang-format -i -style=file:$(CLANG_FORMAT_CONFIG) *.cpp *.h $(PATH_TEST)*.cpp 

check_format :
	clang-format -n -style=file:$(CLANG_FORMAT_CONFIG) *.cpp *.h $(PATH_TEST)*.cpp 

valgrind: test
	valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(TARGET)

cppcheck:
	@cppcheck --enable=all \
	          --suppress=missingIncludeSystem \
	          --suppress=unusedStructMember \
	          --suppress=unmatchedSuppression \
	          --suppress=useInitializationList \
	          --inline-suppr --std=c++20 --language=c++ \
	          -I. -I../materials/linters \
	          --check-level=exhaustive \
	          *.cpp *.h $(PATH_TEST)*.cpp
install:
    sudo apt install clang-format18 -y 
	sudo apt install libgtest-dev -y
	sudo apt -y install lcov

.PHONY: all test test_cov gcov_report clean clean_cov rebuild format check_format valgrind install

