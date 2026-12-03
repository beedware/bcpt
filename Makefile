.DEFAULT_GOAL := help
.DELETE_ON_ERROR:

LANGUAGES := c cpp haskell java python

ifneq ($(word 2,$(filter $(LANGUAGES),$(MAKECMDGOALS))),)
$(error Select one language: $(LANGUAGES))
endif

.PHONY: help clean $(LANGUAGES)
help:
	@echo "Usage: make <c|cpp|haskell|java|python>"
	@echo "       make clean"

clean:
	@$(RM) -- main Main Main.o Main.hi Main.class Main\$$*.class main.pyc

CC := gcc
CXX := g++
GHC := ghc
JAVAC := javac
PYTHON := pypy3

CFLAGS := -O2 -g -Wall -Wextra -Wshadow -Wfatal-errors -std=gnu23 -fsanitize=address,undefined
CXXFLAGS := -O2 -g -Wall -Wextra -Wshadow -Wfatal-errors -std=gnu++23 -fsanitize=address,undefined -D_GLIBCXX_DEBUG -D_GLIBCXX_DEBUG_PEDANTIC
GHCFLAGS := -O2 -Wall
JAVACFLAGS := --release 21 -encoding UTF-8

c: main.c
	@$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) $< -o main -lm $(LDLIBS)

cpp: main.cpp
	@$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(LDFLAGS) $< -o main $(LDLIBS)

haskell: Main
Main: Main.hs Makefile
	@$(GHC) $(GHCFLAGS) $< -o $@

java: Main.class
Main.class: Main.java Makefile
	@$(JAVAC) $(JAVACFLAGS) $<

python: main.pyc
main.pyc: main.py Makefile
	@$(PYTHON) -c 'import py_compile, sys; py_compile.compile(sys.argv[1], sys.argv[2], doraise=True)' $< $@
