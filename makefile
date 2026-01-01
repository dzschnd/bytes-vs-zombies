run: main
	./main
build: src/main.c src/draw.c src/game.c src/plant.c src/terminal.c
	gcc -Wall -Wextra -Iinclude src/main.c src/draw.c src/game.c src/plant.c src/zombie.c src/terminal.c -lpthread -o main
clean: main
	rm main