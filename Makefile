.RECIPEPREFIX := >
.DEFAULT_GOAL := all

CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -Werror -g -O0

HEADER_DIR := Reversi/MS01
HEADER := $(HEADER_DIR)/sysprakClient.h
INCLUDE_FLAGS := -I. -I$(HEADER_DIR)

TEST_PROGRAMS := test_rules test_flips test_cleanUp
OBJECTS := rules.o flips.o cleanUp.o test_rules.o test_flips.o test_cleanUp.o
DEPS := $(OBJECTS:.o=.d)

VALGRIND = valgrind --leak-check=full --show-leak-kinds=all \
                   --track-origins=yes --trace-children=yes \
                   --track-fds=yes --error-exitcode=1

.PHONY: all check-header test test-rules test-flips test-cleanup valgrind clean rebuild

all: check-header $(TEST_PROGRAMS)

check-header: $(HEADER)
>printf '%s\n' '#include "sysprakClient.h"' '#include "sysprakClient.h"' | \
>    $(CC) $(CPPFLAGS) $(INCLUDE_FLAGS) $(CFLAGS) -fsyntax-only -x c -

test_rules: test_rules.o rules.o flips.o
>$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

test_flips: test_flips.o flips.o rules.o
>$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

test_cleanUp: test_cleanUp.o cleanUp.o
>$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

%.o: %.c $(HEADER)
>$(CC) $(CPPFLAGS) $(INCLUDE_FLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

test: all
>./test_rules
>./test_flips
>./test_cleanUp

test-rules: test_rules
>./test_rules

test-flips: test_flips
>./test_flips

test-cleanup: test_cleanUp
>./test_cleanUp

valgrind: all
>$(VALGRIND) ./test_rules
>$(VALGRIND) ./test_flips
>$(VALGRIND) ./test_cleanUp

clean:
>$(RM) $(TEST_PROGRAMS) $(OBJECTS) $(DEPS)

rebuild:
>$(MAKE) clean
>$(MAKE) all

-include $(DEPS)
