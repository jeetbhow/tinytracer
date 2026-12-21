.PHONY: all setup build run test

all: build

setup:
	@if [ -f build/meson-private/coredata.dat ]; then meson setup --reconfigure build; else meson setup build; fi

build:
	meson compile -C build

run:
	cd build && ./tinytracer

test:
	meson test -C build --print-errorlogs
