GRAPHICS=../graphics.o ../image.o ../backend.o ../animation.o ../font.o
AUDIO=../audio/audio.o
ENGINE=../engine.o ../vec3.o ../object.o ../collision.o ../states.o ../engine.o ../map.o ../objects_list.o ../forms.o
CFLAGS=-fPIC -g
LDFLAGS=-Wl,--no-as-needed -lSDL2 -lSDL2_image -lm

# интеграционный тест графики
test_graphics: $(GRAPHICS) graphics.o
	gcc $^ $(LDFLAGS) -o /tmp/graphics && DBUS_FATAL_WARNINGS=0 /tmp/graphics

# интеграционный тест backend
test_backend: ../backend.o ../image.o backend.o
	gcc $^ $(LDFLAGS) -o /tmp/backend && DBUS_FATAL_WARNINGS=0 /tmp/backend

# интеграционный тест audio
test_audio: $(AUDIO) audio.o
	gcc $^ $(LDFLAGS) -o /tmp/audio && DBUS_FATAL_WARNINGS=0 /tmp/audio

# интеграционный тест engine
test_engine: $(ENGINE) $(GRAPHICS) engine.o
	gcc $^ $(LDFLAGS) -o /tmp/engine && DBUS_FATAL_WARNINGS=0 /tmp/engine

# модульный тест objects_list
test_objects_list: ../objects_list.o objects_list.o
	gcc $^ -o /tmp/objects_list && /tmp/objects_list

# модульное тестирование форм
test_forms: ../forms.o forms.o
	gcc $^ -o /tmp/test_forms && /tmp/test_forms

# модульное тестирование коллизий
test_collision: ../collision.o collision.o
	gcc $^ -o /tmp/test_collision && /tmp/test_collision
