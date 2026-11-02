CFLAGS := -std=c11 -g -O0 -fvisibility=hidden -pedantic-errors -Wall -Wextra -Werror=vla

CROSS_COMPILE ?=
CC := $(CROSS_COMPILE)gcc

writer: writer.c
	$(CC) $(CFLAGS) writer.c -o writer

clean:
	rm -f writer $(OBJ)
