test:
	cc -std=c11 -Wall -Wextra -Werror controller.c test.c -o test.out
	./test.out
