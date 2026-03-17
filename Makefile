all:
	g++ main.cpp Game.cpp Player.cpp Platform.cpp CollisionSystem.cpp -o doodle \
	-lsfml-graphics -lsfml-window -lsfml-system

run:
	./doodle

clean:
	rm doodle
