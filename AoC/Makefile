.DEFAULT_GOAL := help
.DELETE_ON_ERROR:

LANGUAGES := c cpp haskell java python
LANGUAGE := $(filter $(LANGUAGES),$(MAKECMDGOALS))
PARTS := one two
build_root := .aoc-build
makefile := $(lastword $(MAKEFILE_LIST))

.PHONY: help clean
help:
	@echo "Usage: make <c|cpp|haskell|java|python> [run]"
	@echo "       make clean"
	@echo "Builds the existing one.<ext> and two.<ext> solutions."
	@echo "Inputs: <part>.inp and <part>.*.inp (numbered samples also run for part one)."

clean:
	@$(RM) -r -- $(build_root)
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

build_dir := $(build_root)/$(LANGUAGE)
artifact := solution
program = ./$(build_dir)/$$part/$(artifact)

ifeq ($(LANGUAGE),c)
ext := c
compile = $(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) $< -o $@ -lm $(LDLIBS)
else ifeq ($(LANGUAGE),cpp)
ext := cpp
compile = $(CXX) $(CPPFLAGS) $(CXXFLAGS) $(LDFLAGS) $< -o $@ $(LDLIBS)
else ifeq ($(LANGUAGE),haskell)
ext := hs
compile = $(GHC) $(GHCFLAGS) -outputdir $(@D) $< -o $@
else ifeq ($(LANGUAGE),java)
ext := java
artifact := .compiled
compile = $(JAVAC) $(JAVACFLAGS) -d $(@D) $< && touch $@
program = $(JAVA) $(JAVAFLAGS) -cp $(build_dir)/$$part "$$part"
else
ext := py
artifact := solution.pyc
compile = $(PYTHON) -c 'import py_compile, sys; py_compile.compile(sys.argv[1], sys.argv[2], doraise=True)' $< $@
program = $(PYTHON) "$$part.py"
endif

parts := $(patsubst %.$(ext),%,$(wildcard $(addsuffix .$(ext),$(PARTS))))
ifeq ($(parts),)
$(error No $(LANGUAGE) solutions found; expected one.$(ext) or two.$(ext))
endif

outputs := $(addprefix $(build_dir)/,$(addsuffix /$(artifact),$(parts)))

.PHONY: $(LANGUAGE) run
$(LANGUAGE): $(outputs)

$(outputs): $(build_dir)/%/$(artifact): %.$(ext) $(makefile)
	@mkdir -p -- $(@D)
	@$(compile)

ifneq ($(filter c cpp,$(LANGUAGE)),)
.PHONY: FORCE
$(outputs): FORCE
endif

run: $(LANGUAGE)
	@status=0; actual=; manual=; \
	trap 'rm -f -- $${actual:+"$$actual"} $${manual:+"$$manual"}' EXIT; \
	for part in $(parts); do \
		set -- "$$part".*.inp "$$part.inp"; \
		if [ "$$part" = one ]; then set -- [0-9]*.inp "$$@"; fi; \
		tested=0; \
		for input do \
			[ -f "$$input" ] || continue; \
			tested=1; \
			test=$${input%.inp}; \
			printf '%s: Test %s\n' "$$part" "$$test" >&2; \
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
		if [ "$$tested" -eq 0 ]; then \
			printf '%s: Manual run (standard input)\n' "$$part" >&2; \
			if [ ! -t 0 ] && [ "$(words $(parts))" -gt 1 ]; then \
				if [ -z "$$manual" ]; then \
					manual=$$(mktemp) && cat >"$$manual" || exit 1; \
				fi; \
				$(program) <"$$manual" || status=1; \
			else \
				$(program) || status=1; \
			fi; \
		fi; \
	done; \
	exit $$status
endif
