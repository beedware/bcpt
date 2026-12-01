.DEFAULT_GOAL := help
.DELETE_ON_ERROR:

LANGUAGES := c cpp haskell java python
LANGUAGE := $(filter $(LANGUAGES),$(MAKECMDGOALS))

.PHONY: help clean
help:
	@echo "Usage: make <c|cpp|haskell|java|python> [run]"
	@echo "       make clean"

clean:
	@$(RM) -- main Main Main.o Main.hi Main.class Main\$$*.class __pycache__/main.*.pyc
	@rmdir -- __pycache__ 2>/dev/null || :
	@for input in *.inp; do \
		[ -f "$$input" ] || continue; \
		$(RM) -- "$${input%.inp}.err" || exit $$?; \
	done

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

ifeq ($(LANGUAGE),c)
source := main.c
output := main
compile = $(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) $(source) -o $(output) -lm $(LDLIBS)
program := ./$(output)
else ifeq ($(LANGUAGE),cpp)
source := main.cpp
output := main
compile = $(CXX) $(CPPFLAGS) $(CXXFLAGS) $(LDFLAGS) $(source) -o $(output) $(LDLIBS)
program := ./$(output)
else ifeq ($(LANGUAGE),haskell)
source := Main.hs
output := Main
compile = $(GHC) $(GHCFLAGS) $(source) -o $(output)
program := ./$(output)
else ifeq ($(LANGUAGE),java)
source := Main.java
output := Main.class
compile = $(JAVAC) $(JAVACFLAGS) $(source)
program = $(JAVA) $(JAVAFLAGS) -cp . Main
else
source := main.py
compile = $(PYTHON) -m py_compile $(source)
program = $(PYTHON) $(source)
endif

.PHONY: $(LANGUAGE) run

ifneq ($(output),)
$(LANGUAGE): $(output)
	@:

$(output): $(source) Makefile
	@$(compile)

# C and C++ share an output name, so always build the requested language.
ifneq ($(filter c cpp,$(LANGUAGE)),)
.PHONY: FORCE
$(output): FORCE
endif
else
$(LANGUAGE): $(source)
	@$(compile)
endif

run: $(LANGUAGE)
	@status=0; actual=; \
	trap 'if [ -n "$$actual" ]; then rm -f "$$actual"; fi' EXIT; \
	for input in *.inp; do \
		[ -f "$$input" ] || continue; \
		test=$${input%.inp}; \
		printf 'Test %s\n' "$$test" >&2; \
		if [ -f "$$test.out" ]; then \
			[ -n "$$actual" ] || actual=$$(mktemp) || exit 1; \
			if $(program) <"$$input" >"$$actual" 2>"$$test.err"; then \
				if diff --color=auto -u -- "$$test.out" "$$actual"; then \
					printf '  PASS\n' >&2; \
				else \
					status=1; \
				fi; \
			else \
				printf '  Program failed; see %s.err\n' "$$test" >&2; \
				status=1; \
			fi; \
		else \
			printf '  No expected output; showing actual output:\n' >&2; \
			if ! $(program) <"$$input" 2>"$$test.err"; then \
				printf '  Program failed; see %s.err\n' "$$test" >&2; \
				status=1; \
			fi; \
		fi; \
	done; \
	printf 'Manual run (standard input)\n' >&2; \
	$(program) || exit $$?; \
	exit $$status
endif
