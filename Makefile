main: main.c
		$(CC) main.c -o main -Wall -Wextra -pedantic -std=c99
mouse: mouse_move.c
		$(CC) mouse_move.c -o mouse -Wall -Wextra -pedantic -std=c99
clean: 
		rm main
