# Compiler und Compileroptionen
CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -Werror -g
CPPFLAGS += -MMD -MP

# Valgrind-Konfiguration
VALGRIND = valgrind --leak-check=full \
                    --show-leak-kinds=all \
                    --track-origins=yes \
                    --trace-children=yes \
                    --track-fds=yes \
                    --error-exitcode=1

# Ausfuehrbare Programme
PROGRAMS = rules flips test_cleanUp

# Objektdateien
OBJECTS = rules.o \
          flips.o \
          cleanUp.o \
          test_rules.o \
          test_flips.o \
          test_cleanUp.o

# Automatisch erzeugte Abhaengigkeitsdateien
DEPS = $(OBJECTS:.o=.d)

# Virtuelle Ziele
.PHONY: all test test-rules test-flips test-cleanup \
        valgrind clean rebuild help


# 1. Alle Programme kompilieren
all: $(PROGRAMS)


# 2. Regelwerk kompilieren
rules: rules.o flips.o test_rules.o
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@


# 3. Umdrehen kompilieren
flips: rules.o flips.o test_flips.o
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@


# 4. CleanUp kompilieren
test_cleanUp: cleanUp.o test_cleanUp.o
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@


# 5. Objektdateien erzeugen
%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@


# 6. Regelwerk testen
test-rules: rules
	./rules


# 7. Umdrehen testen
test-flips: flips
	./flips


# 8. CleanUp testen
test-cleanup: test_cleanUp
	./test_cleanUp


# 9. Alle Unit-Tests ausfuehren
test: test-rules test-flips test-cleanup


# 10. Speicher- und Ressourcenpruefung
valgrind: all
	$(VALGRIND) ./rules
	$(VALGRIND) ./flips
	$(VALGRIND) ./test_cleanUp


# 11. Generierte Dateien entfernen
clean:
	$(RM) $(PROGRAMS) $(OBJECTS) $(DEPS)


# 12. Vollstaendige Neukompilierung
rebuild:
	$(MAKE) clean
	$(MAKE) all


# 13. Verfuegbare Befehle anzeigen
help:
	@echo "========================================"
	@echo "       Reversi - MS02 Makefile"
	@echo "========================================"
	@echo "make              - Compile all programs"
	@echo "make rules        - Compile rules"
	@echo "make flips        - Compile flips"
	@echo "make test_cleanUp - Compile CleanUp"
	@echo "make test-rules   - Test rules"
	@echo "make test-flips   - Test flips"
	@echo "make test-cleanup - Test CleanUp"
	@echo "make test         - Run all tests"
	@echo "make valgrind     - Check memory and resources"
	@echo "make clean        - Remove generated files"
	@echo "make rebuild      - Rebuild all programs"
	@echo "make help         - Display available commands"
	@echo "========================================"


# 14. Header-Abhaengigkeiten einbinden
-include $(DEPS)
