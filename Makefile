.PHONY: all run clean

all: build/hi.exe

build/hi.exe: build/main.o | build
	gcc $(CFLAGS) -o $@ $^ -Lexternal/raylib/lib -lraylib -lgdi32 -lwinmm

build/%.o: src/%.c | build
	gcc $(CFLAGS) -Iexternal/raylib/include -c $< -o $@

build:
	mkdir -p build

run: build/hi.exe
	./build/hi.exe

clean:
	rm -rf build