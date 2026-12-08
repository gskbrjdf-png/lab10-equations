CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -g
TARGET = task
SRCS = src/main.c src/functions.c src/methods.c src/io.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
  $(CC) $(CFLAGS) -o $(TARGET) $(OBJS) -lm

%.o: %.c
  $(CC) $(CFLAGS) -c $< -o $@

clean:
  rm -f $(OBJS) $(TARGET) report.txt
