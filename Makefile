CXX ?= g++
CXXFLAGS ?= -std=c++14 -O2 -Wall -Wextra -Iinclude
LIB_SRCS := $(filter-out src/main.cpp,$(wildcard src/*.cpp))

.PHONY: all test bench clean

all: build/memkv_cli

build/memkv_cli: src/main.cpp $(LIB_SRCS)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) src/main.cpp $(LIB_SRCS) -o build/memkv_cli

test:
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -Itests tests/test_main.cpp $(LIB_SRCS) -o build/memkv_tests
	./build/memkv_tests

bench: build/memkv_cli
	./build/memkv_cli --bench 50000

clean:
	rm -rf build
