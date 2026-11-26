CXX ?= c++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic

CORE = $(wildcard src/passenger/*.cpp src/driver/*.cpp src/dispatcher/*.cpp src/taxi/*.cpp src/request/*.cpp)
SOURCES = src/main.cpp $(wildcard src/app/*.cpp) $(CORE)

HEADERS = $(wildcard src/*/*.h src/*/*.tpp)

.PHONY: all run demo clean

all: build/lr5

build/lr5: $(SOURCES) $(HEADERS) Makefile
	mkdir -p build
	$(CXX) $(CXXFLAGS) -Isrc $(SOURCES) -o $@

run: build/lr5
	./build/lr5

demo: build/lr5
	./build/lr5 --demo

clean:
	rm -rf build
