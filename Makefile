CXX ?= g++
CXXFLAGS ?= -std=c++26 -O2 -Wall -Wextra -Wpedantic -Werror

all: target/sudoku

target/sudoku: sudoku.cpp sudoku.h terminale.h progressbar.h
	mkdir -p target
	$(CXX) $(CXXFLAGS) -o $@ sudoku.cpp

run: target/sudoku
	./target/sudoku

# binario Linux statico compilato in Docker (g++ 14); MARCH=<valore> per scegliere -march
docker:
	docker build --target export --output type=local,dest=target $(if $(MARCH),--build-arg MARCH=$(MARCH)) .

clean:
	rm -rf target

.PHONY: all run docker clean
