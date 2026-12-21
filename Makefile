.PHONY: all setup build run test

all: build

setup:
	@if [ -f build/meson-private/coredata.dat ]; then meson setup --reconfigure build; else meson setup build; fi

build: setup
	meson compile -C build

run: build
	cd build && ./tinytracer

test: setup
	meson test -C build --print-errorlogs
