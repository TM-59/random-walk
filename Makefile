CC      ?= cc
CFLAGS  ?= -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror
LDLIBS  += -lm
PYTHON  ?= python3

MODEL   := src/walk.c
HEADERS := src/walk.h

.PHONY: all test check clean
all: test_walk

test_walk: $(MODEL) tests/test_walk.c $(HEADERS) tests/check.h
	$(CC) $(CFLAGS) -o $@ $(MODEL) tests/test_walk.c $(LDLIBS)

# Unit tests of the models against theory.
test: test_walk
	./test_walk

# Build and tests.
check: all test

clean:
	rm -f test_walk theory_figs
