all:
	g++ main.cpp Game.cpp Player.cpp Platform.cpp CollisionSystem.cpp Utils.cpp MovingPlatform.cpp BreakablePlatform.cpp Spring.cpp -o doodle \
	-lsfml-graphics -lsfml-window -lsfml-system

run:
	./doodle

clean:
	rm doodle
