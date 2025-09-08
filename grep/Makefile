CC = gcc
CFLAGS = -Wall -Wextra -Werror -D_XOPEN_SOURCE=700
TARGET = s21_grep

OBJS = main.o grep.o

all : $(TARGET)

$(TARGET) : $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

%.o: %.c grep.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f  $(OBJS) $(TARGET)