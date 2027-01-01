GRAPHICS=../graphics.o ../image.o ../backend.o ../animation.o ../font.o
CFLAGS=-fPIC -g
LDFLAGS=-Wl,--no-as-needed -lSDL2 -lSDL2_image -lm

# интеграционный тест графики
test_graphics: $(GRAPHICS) graphics.o
	gcc $^ $(LDFLAGS) -o /tmp/graphics && DBUS_FATAL_WARNINGS=0 /tmp/graphics

# интеграционный тест backend
test_backend: ../backend.o ../image.o backend.o
	gcc $^ $(LDFLAGS) -o /tmp/backend && DBUS_FATAL_WARNINGS=0 /tmp/backend
