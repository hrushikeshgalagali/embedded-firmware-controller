CC ?= gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -Wconversion -Wshadow -pedantic
.PHONY: test sanitize analyze
test:
	$(CC) $(CFLAGS) controller.c test.c -o test.out
	./test.out
	$(CC) $(CFLAGS) controller.c test_extended.c -o extended.out
	./extended.out
sanitize:
	$(CC) $(CFLAGS) -g -fsanitize=address,undefined -fno-omit-frame-pointer controller.c test_extended.c -o sanitized.out
	./sanitized.out
analyze:
	gcc $(CFLAGS) -fanalyzer -c controller.c -o controller.out
	size controller.out
