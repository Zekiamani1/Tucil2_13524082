CC = g++
# Include debug symbols, disable optimizations, and enable pthread for async
CFLAGS = -Wall -g -O0 -pthread

SRC := $(wildcard src/*.cpp src/*/*.cpp)
OBJS := $(SRC:src/%.cpp=build/%.o)

all: bin/main

bin/main: $(OBJS)
	mkdir -p bin
	$(CC) $(OBJS) -o $@

build/%.o: src/%.cpp
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf build bin

run: bin/main
	./bin/main
