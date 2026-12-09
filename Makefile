CXX ?= g++
CXXFLAGS ?= -std=c++26 -O2 -Wall -Wextra -Wpedantic -Werror

sudoku: sudoku.cpp sudoku.h progressbar.h
	$(CXX) $(CXXFLAGS) -o $@ sudoku.cpp

# binario Linux statico compilato in Docker (g++ 14); MARCH=<valore> per scegliere -march
docker:
	docker build --target export --output type=local,dest=. $(if $(MARCH),--build-arg MARCH=$(MARCH)) .

clean:
	rm -f sudoku

.PHONY: docker clean
