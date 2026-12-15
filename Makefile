PROJDIR := $(realpath $(CURDIR))
HEADERS = $(wildcard $(PROJDIR)/*.h)
BIN := $(PROJDIR)/bin
TESTS := $(PROJDIR)/tests
DOCS := $(PROJDIR)/docs
VERSION := $(shell git describe --tags --dirty --always)
DIST := dist$(VERSION).tar.gz
CFLAGS := -std=c99 -Wall -Wextra -pedantic -Wshadow -Wconversion -Wpointer-arith -Wswitch-enum
CFLAGS += -Wstrict-prototypes -Wold-style-definition -Wcast-align -Wundef -Wvla -Wformat=2 -Wdouble-promotion -Wredundant-decls \
          -Wnull-dereference -Wduplicated-cond -Wduplicated-branches -Wlogical-op

.PHONY: all dist tests clean

all: dist

dist:
	python build.py
	tar -czvf $(DIST) -C dist . && mv $(DIST) dist/

$(BIN):
	mkdir -p $(BIN)

$(BIN)/test_main: $(TESTS)/test_main.c $(HEADERS) | $(BIN)
	gcc $(CFLAGS) $< -o $@

tests: $(BIN)/test_main
	./$(notdir $(BIN))/test_main

docs:
	doxygen

clean:
	rm -rfv dist $(DOCS) $(BIN)
