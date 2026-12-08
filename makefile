SRC=generator.o main.o rooms.o skull.o player.o
LIB=engine/libengine.a
LDFLAGS=-L./engine -lengine -lSDL2 -lSDL2_image -lm
CFLAGS=-g

/tmp/platformer: $(SRC) $(LIB)
	make -C engine
	gcc -o $@ $(SRC) $(LDFLAGS)

$(LIB):
	make -C engine
