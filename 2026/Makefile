CC = gcc
CFLAGS = -std=c2x -Wall -Wextra -Wpedantic -Werror

main: main.c
	if not exist compiled mkdir compiled
	$(CC) $(CFLAGS) main.c -o ./compiled/main

run: main
	./compiled/main

clean:
	rm -f ./compiled/main

.PHONY: run clean
