.DEFAULT_GOAL := help
.DELETE_ON_ERROR:

LANGUAGES := c cpp haskell java python
LANGUAGE := $(filter $(LANGUAGES),$(MAKECMDGOALS))
PARTS := one two
makefile := $(lastword $(MAKEFILE_LIST))

.PHONY: help clean
help:
	@echo "Usage: make <c|cpp|haskell|java|python> [run]"
	@echo "       make clean"
	@echo "Sources: one.c/two.c, one.cpp/two.cpp, Main.hs, Main.java, or main.py."
	@echo "Add run to feed one.inp to part one and two.inp to part two."
	@echo "Haskell, Java, and Python use the same entry point for each input found."

clean:
	@$(RM) -- $(PARTS) Main Main.o Main.hi Main.class Main\$$*.class main.pyc

ifneq ($(filter-out help clean,$(MAKECMDGOALS)),)
ifneq ($(words $(LANGUAGE)),1)
$(error Select one language: $(LANGUAGES))
endif

ifneq ($(filter-out $(LANGUAGE) run,$(MAKECMDGOALS)),)
$(error Usage: make $(LANGUAGE) [run])
endif

CC := gcc
CXX := g++
GHC := ghc
JAVAC := javac
JAVA := java
PYTHON := pypy3

CFLAGS := -O2 -g -Wall -Wextra -Wshadow -Wfatal-errors -std=gnu23 -fsanitize=address,undefined
CXXFLAGS := -O2 -g -Wall -Wextra -Wshadow -Wfatal-errors -std=gnu++23 -fsanitize=address,undefined -D_GLIBCXX_DEBUG -D_GLIBCXX_DEBUG_PEDANTIC
GHCFLAGS := -O2 -Wall
JAVACFLAGS := --release 21 -encoding UTF-8
JAVAFLAGS := -Dfile.encoding=UTF-8

output_ext :=
names := $(PARTS)
program = "./$$name"

ifeq ($(LANGUAGE),c)
ext := c
compile = $(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) $< -o $@ -lm $(LDLIBS)
else ifeq ($(LANGUAGE),cpp)
ext := cpp
compile = $(CXX) $(CPPFLAGS) $(CXXFLAGS) $(LDFLAGS) $< -o $@ $(LDLIBS)
else ifeq ($(LANGUAGE),haskell)
ext := hs
names := Main
compile = $(GHC) $(GHCFLAGS) -fforce-recomp $< -o $@
else ifeq ($(LANGUAGE),java)
ext := java
names := Main
output_ext := .class
compile = $(JAVAC) $(JAVACFLAGS) -d . $<
program = $(JAVA) $(JAVAFLAGS) -cp . "$$name"
else
ext := py
names := main
output_ext := .pyc
compile = $(PYTHON) -c 'import py_compile, sys; py_compile.compile(sys.argv[1], sys.argv[2], doraise=True)' $< $@
program = $(PYTHON) "$$name.py"
endif

sources := $(addsuffix .$(ext),$(names))
solutions := $(basename $(wildcard $(sources)))
ifeq ($(solutions),)
$(error No $(LANGUAGE) solutions found; expected $(sources))
endif

outputs := $(addsuffix $(output_ext),$(solutions))
ifneq ($(filter c cpp,$(LANGUAGE)),)
run_parts := $(solutions)
run_name = $$part
else
run_parts := $(basename $(wildcard $(addsuffix .inp,$(PARTS))))
run_name := $(solutions)
endif

.PHONY: $(LANGUAGE) run
$(LANGUAGE): $(outputs)

$(outputs): %$(output_ext): %.$(ext) $(makefile)
	@$(compile)

ifeq ($(output_ext),)
.PHONY: FORCE
$(outputs): FORCE
endif

run: $(LANGUAGE)
	@status=0; \
	if [ -z "$(run_parts)" ]; then \
		echo "No inputs found; expected one.inp or two.inp" >&2; exit 1; \
	fi; \
	for part in $(run_parts); do \
		name=$(run_name); \
		$(program) <"$$part.inp" || status=$$?; \
	done; \
	exit $$status
endif
