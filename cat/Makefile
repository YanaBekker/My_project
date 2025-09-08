CC = gcc
CFLAGS = -Wall -Wextra -Werror -D_XOPEN_SOURCE=700
TARGET = s21_cat

OBJS = main.o cat.o

all : $(TARGET)

$(TARGET) : $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

%.o: %.c cat.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f  $(OBJS) $(TARGET)