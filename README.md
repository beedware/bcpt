# Beed's Competitive Programming Training

This is my personal repository for practicing competitive programming and
maintaining reusable templates for contests. I use it to work through problems,
revisit algorithms and data structures, and refine my contest setup as I learn.

## Supported Languages

The Nix development shell (`nix develop`) provides these languages and toolchains:

| Language                                                                                           | Version-specific documentation                                         |
| -------------------------------------------------------------------------------------------------- | ---------------------------------------------------------------------- |
| [C23](https://gcc.gnu.org/gcc-16/)                                                                 | [C23 reference](https://en.cppreference.com/c)                         |
| [C++23](https://gcc.gnu.org/gcc-16/)                                                               | [C++23 reference](https://en.cppreference.com/cpp)                     |
| [Java 21](https://www.oracle.com/java/technologies/javase/jdk21-0-13-later-archive-downloads.html) | [Java SE 21 documentation](https://docs.oracle.com/en/java/javase/21/) |
| [Python 3.11](https://buildbot.pypy.org/pypy/)                                                     | [Python 3.11 documentation](https://docs.python.org/3.11/)             |

## Building and Running

For a new problem, copy the root `Makefile` and the matching starter file
(`main.c`, `main.cpp`, `Main.java`, or `main.py`) into the problem directory.
Run `make` there with `c`, `cpp`, `java`, or `python` as the language.

- `make cpp` builds the solution. `make python` checks Python syntax.
- `make cpp run` builds the solution and runs every `*.in` file in the problem
  directory. For `1.in`, it compares the result to `1.out` if present, or
  prints the result otherwise. Stderr goes to `1.err`. Git can track the
  `.in` and `.out` files but ignores the `.err` logs.
- After the tests, the program runs once more with standard input for manual
  testing, even if a test failed. With no test files, it goes straight to the
  manual run. Press Ctrl-D to send end-of-input in the terminal.

Copy the root `hash.sh` into a problem directory and run `./hash.sh` to print a
six-character source hash. If there is more than one solution, pass a filename
such as `./hash.sh main.cpp`. C and C++ are preprocessed and stripped of
whitespace; Java and Python are hashed as written.

## References

- [KACTL (KTH Algorithm Competition Template Library)](https://github.com/kth-competitive-programming/kactl/blob/main/kactl.pdf)
- [Competitive Programmer's Handbook by Antti Laaksonen](https://cses.fi/book/book.pdf)
- [DevDocs](https://devdocs.io/) — searchable programming language and API documentation.
