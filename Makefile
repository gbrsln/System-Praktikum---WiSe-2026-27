# Compiler und Compileroptionen
CC := gcc
CFLAGS := -std=c17 -Wall -Wextra -Werror -g
CPPFLAGS := -MMD -MP
LDFLAGS :=
LDLIBS :=

# Ausfuehrbare Testprogramme
TARGETS := rules flips test_cleanUp

# Objektdateien
RULES_OBJ := rules.o flips.o test_rules.o
FLIPS_OBJ := rules.o flips.o test_flips.o
CLEANUP_OBJ := cleanUp.o test_cleanUp.o

OBJECTS := $(sort $(RULES_OBJ) $(FLIPS_OBJ) $(CLEANUP_OBJ))
DEPS := $(OBJECTS:.o=.d)

# Pseudo-Ziele
.PHONY: all test test-rules test-flips test-cleanup
.PHONY: clean rebuild valgrind help

# Standardziel
all: $(TARGETS)

# Regelwerk
rules: $(RULES_OBJ)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

# Umdrehen
flips: $(FLIPS_OBJ)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

# Ressourcenfreigabe
test_cleanUp: $(CLEANUP_OBJ)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

# Quelldateien zu Objektdateien kompilieren
%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

# Regelwerk testen
test-rules: rules
	@echo "=== Test: Regelwerk ==="
	./rules

# Umdrehen testen
test-flips: flips
	@echo "=== Test: Umdrehen ==="
	./flips

# CleanUp testen
test-cleanup: test_cleanUp
	@echo "=== Test: CleanUp ==="
	./test_cleanUp

# Alle Tests ausfuehren
test: test-rules test-flips test-cleanup
	@echo "=== Alle Tests bestanden ==="

# Speicherfehler und Memory Leaks ueberpruefen
valgrind: all
	valgrind --leak-check=full --show-leak-kinds=all --error-exitcode=1 ./rules
	valgrind