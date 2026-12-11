SRC=generator.o main.o rooms.o rooms3.o skull.o player.o plat.o
LIB=engine/*.c engine/*.h engine/audio/*.c engine/audio/*.h
LDFLAGS=-L./engine -lengine -lSDL2 -lSDL2_image -lm
CFLAGS=-g

/tmp/platformer: $(SRC) $(LIB)
	make -C engine
	gcc -o $@ $(SRC) $(LDFLAGS)

$(LIB):
	make -C engine

run: /tmp/platformer
	DBUS_FATAL_WARNINGS=0 /tmp/platformer
