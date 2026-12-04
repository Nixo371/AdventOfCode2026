SRCDIRS = . ../common
INCDIRS = . ../lib
LIBDIRS = ../lib

CC = gcc
FLAGS = -Wall -Wextra -Werror $(foreach D, $(INCDIRS), -I$(D))

SRCS = $(foreach D, $(SRCDIRS), $(wildcard $(D)/*.c))
OBJS = $(patsubst %.c, %.o, $(SRCS))

all: $(OBJS)
	$(CC) $^ $(foreach D, $(LIBDIRS), -L$(D)) -lhashtable

%.o: %.c
	$(CC) $(FLAGS) -c -o $@ $<

clean:
	rm -rf $(OBJS)

.PHONY: all test clean
