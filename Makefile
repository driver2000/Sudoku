CXX ?= g++
CXXFLAGS ?= -std=c++26 -O2 -Wall -Wextra -Wpedantic -Werror

target/sudoku: sudoku.cpp sudoku.h progressbar.h
	mkdir -p target
	$(CXX) $(CXXFLAGS) -o $@ sudoku.cpp

# binario Linux statico compilato in Docker (g++ 14); MARCH=<valore> per scegliere -march
docker:
	docker build --target export --output type=local,dest=target $(if $(MARCH),--build-arg MARCH=$(MARCH)) .

clean:
	rm -rf target

.PHONY: docker clean
