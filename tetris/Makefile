.PHONY: all install uninstall test dvi clean dist gcov_report valgrind_test cppcheck format

CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11
COVERAGE = -fprofile-arcs -ftest-coverage
LIBS = -lcheck -lsubunit -lm -lncurses
COVERAGE_FLAGS = --coverage

SRC_DIR = .
BACKEND_DIR = brick_game/tetris
FRONTEND_DIR = gui/cli
TEST_DIR = tests
CLANG_FORMAT_CONFIG = ../materials/linters/.clang-format

SRC = $(wildcard $(SRC_DIR)/*.c $(BACKEND_DIR)/*.c $(FRONTEND_DIR)/*.c)
TEST_SRC = $(wildcard $(TEST_DIR)/*.c $(BACKEND_DIR)/*.c $(FRONTEND_DIR)/*.c)
HEADERS = $(wildcard $(TEST_DIR)/*.h $(SRC_DIR)/*.h $(BACKEND_DIR)/*.h $(FRONTEND_DIR)/*.h)

OBJ = $(SRC:.c=.o)
TEST_OBJ = $(TEST_SRC:.c=.o)
OBJ_COV = $(patsubst %.c, %_cov.o, $(TEST_SRC))

TARGET = tetris

PREFIX ?= .
DESTDIR ?=
INSTALL_DIR = $(DESTDIR)$(PREFIX)/bin

all: $(TARGET) test gcov_report

$(TARGET): $(OBJ)
	$(CC) $^ -o $@ $(LIBS)

test: $(TEST_OBJ)
	$(CC) $^ -o $@ $(LIBS) 
	./test

%.o: %.c 
	$(CC) $(CFLAGS) -c $< -o $@

%_cov.o: %.c
	$(CC) $(CFLAGS) $(COVERAGE_FLAGS) -c $< -o $@

install: $(TARGET)
	mkdir -p $(INSTALL_DIR)
	cp $(TARGET) $(INSTALL_DIR)/

uninstall:
	rm -f $(INSTALL_DIR)/$(TARGET)

clean:
	find . -name "*.o" -delete
	find . -name "*.gcno" -delete
	find . -name "*.gcda" -delete
	rm -rf $(TARGET) test coverage.info gcov_report
	rm -rf bin
	rm doc.tex doc.dvi doc.log tetris.tar.gz high_score.txt
	
dist:
	tar -czf tetris.tar.gz $(SRC) $(HEADERS) Makefile

gcov_report: $(OBJ_COV)
	$(CC) $(COVERAGE_FLAGS) $(OBJ_COV) $(LIBS) -o test
	./test
	lcov --capture --directory . --output-file coverage.info
	genhtml coverage.info --output-directory gcov_report

dvi: ../README.md
	@printf "\\documentclass{article}\n\\begin{document}\n" > doc.tex
	@sed 's/[[:cntrl:]]//g' $< >> doc.tex
	@printf "\\end{document}\n" >> doc.tex
	latex doc.tex

valgrind: test $(TARGET)
	valgrind --leak-check=full --track-origins=yes --suppressions=ncurses.supp ./test
	valgrind --leak-check=full --track-origins=yes --suppressions=ncurses.supp ./$(TARGET)

cppcheck:
	cppcheck --enable=all --std=c11 --check-level=exhaustive --disable=information --suppress=missingIncludeSystem --suppress=missingInclude --suppress=checkersReport ../src

format:
	clang-format -n --style=file:$(CLANG_FORMAT_CONFIG) $(SRC) $(TEST_SRC) $(HEADERS)