AUDIO=engine/audio/audio.c engine/audio/synth.c
ENGINE=engine/graphics.o engine/image.o engine/backend.o engine/animation.o engine/vec3.o engine/world.o $(AUDIO)
SRC=$(ENGINE) generator.o main.o rooms.o
LDFLAGS=-lSDL2 -lSDL2_image -lm
CFLAGS=-g

/tmp/platformer: $(SRC)
	gcc $^ -o $@ $(LDFLAGS)
