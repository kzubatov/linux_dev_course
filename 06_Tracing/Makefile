CC=gcc
.RECIPEPREFIX=:
DESTDIR ?= /usr
BIN ?= bin

.PHONY: clean install

move: move.c
:   $(CC) move.c -Wall -Wextra -o move

clean:
:		rm -f *~ *.o move

install: move
:               install -D move $(DESTDIR)/$(BIN)/move

