# Makefile für das Coroutinen-Lernprojekt

CC = gcc
CFLAGS = -Wall -Wextra -g -O0
TARGET_ARCH = x86_64

# Alle Programme
PROGRAMS = step1 step2 step4_test step5_game

all: $(PROGRAMS)
	@echo "✅ Alle Programme kompiliert!"
	@echo "Führe aus: make run"

# Step 1: setjmp Basics
step1: step1_setjmp_basics.c
	$(CC) $(CFLAGS) -o step1 step1_setjmp_basics.c
	@echo "✅ step1 kompiliert"

# Step 2: Einfache Coroutinen
step2: step2_simple_coroutine.c
	$(CC) $(CFLAGS) -o step2 step2_simple_coroutine.c
	@echo "✅ step2 kompiliert"

# Step 4: Producer-Consumer (benötigt step3 Bibliothek)
step4_test: step3_coroutine_lib.c step3_coroutine_lib.h step4_producer_consumer.c
	$(CC) $(CFLAGS) -o step4_test step3_coroutine_lib.c step4_producer_consumer.c
	@echo "✅ step4_test kompiliert"

# Step 5: Game Engine (benötigt step3 Bibliothek)
step5_game: step3_coroutine_lib.c step3_coroutine_lib.h step5_game_engine.c
	$(CC) $(CFLAGS) -o step5_game step3_coroutine_lib.c step5_game_engine.c
	@echo "✅ step5_game kompiliert"

# Führe alle Programme aus
run: all
	@echo ""
	@echo "========================================"
	@echo "STEP 1: setjmp Basics"
	@echo "========================================"
	./step1
	@echo ""
	@echo "========================================"
	@echo "STEP 2: Einfache Coroutinen"
	@echo "========================================"
	./step2
	@echo ""
	@echo "========================================"
	@echo "STEP 4: Producer-Consumer"
	@echo "========================================"
	./step4_test
	@echo ""
	@echo "========================================"
	@echo "STEP 5: Game Engine"
	@echo "========================================"
	./step5_game

# Führe nur das Game aus
game: step5_game
	./step5_game

# Cleanup
clean:
	rm -f $(PROGRAMS) *.o *.exe
	@echo "🧹 Aufgeräumt!"

# Hilfe
help:
	@echo "Makefile für Coroutinen-Lernprojekt"
	@echo ""
	@echo "Targets:"
	@echo "  make all     - Kompiliert alle Programme"
	@echo "  make run     - Kompiliert und führt alle aus"
	@echo "  make game    - Kompiliert und führt nur das Game aus"
	@echo "  make step1   - Kompiliert nur Step 1"
	@echo "  make step2   - Kompiliert nur Step 2"
	@echo "  make clean   - Räumt auf"
	@echo ""
	@echo "Einzelne Schritte:"
	@echo "  ./step1          - setjmp/longjmp Basics"
	@echo "  ./step2          - Einfache Coroutinen"
	@echo "  ./step4_test     - Producer-Consumer"
	@echo "  ./step5_game     - Game Engine 🎮"

.PHONY: all run game clean help
