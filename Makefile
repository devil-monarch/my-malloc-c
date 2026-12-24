```makefile
CC = gcc
CFLAGS = -Wall -Wextra -O2

all: my_malloc

my_malloc: my_malloc.c
	$(CC)$(CFLAGS) my_malloc.c -o my_malloc

run: my_malloc
	./my_malloc

clean:
	rm -f my_malloc
