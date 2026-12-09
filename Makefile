# Goo Material: engine + offline preview/export tool. The Hyprland plugin has its
# own Makefile in plugin/. Nothing is pre-rendered: the engine draws every frame.

CXX      ?= g++
CXXFLAGS ?= -O3 -march=native -ffast-math -fno-finite-math-only -g
CXXFLAGS += -std=c++23 -Wall -Wextra -Wno-missing-field-initializers

all: build/goopreview

build/goopreview: tools/preview.cpp tools/showcase.inc engine/goo.cpp engine/goo.hpp | build
	$(CXX) $(CXXFLAGS) -o $@ tools/preview.cpp engine/goo.cpp -lz

build:
	mkdir -p build

clean:
	rm -rf build

# --- packaging ------------------------------------------------------------
install:            ## build, install and switch to it (Hyprland plugin + Xcursor theme)
	./install.sh

install-theme:      ## only the animated Xcursor theme (any desktop)
	./install.sh --theme-only

uninstall:          ## remove everything and restore the previous cursor
	./uninstall.sh

gifs: build/goopreview     ## re-render docs/demo.gif and docs/gallery.gif
	TOOL=build/goopreview TITLE="Goo Material" tools/make-gifs.sh

dist: build/goopreview     ## dist/Goo.tar.gz: the prebuilt Xcursor theme for releases
	rm -rf dist/tmp && mkdir -p dist/tmp
	for s in 24 32 48; do ./build/goopreview export dist/tmp/$$s --size $$s --frames 60 --fps 20; done
	python3 theme/build-xcursor.py dist/tmp/Goo dist/tmp/24:24 dist/tmp/32:32 dist/tmp/48:48
	tar -C dist/tmp -czf dist/Goo.tar.gz Goo
	rm -rf dist/tmp

.PHONY: all clean install install-theme uninstall gifs dist

