.PHONY: build test clean nix-build

build:
	cmake -S . -B build -GNinja
	cmake --build build

test: build
	ctest --test-dir build

clean:
	rm -rf build

nix-build:
	nix build .
