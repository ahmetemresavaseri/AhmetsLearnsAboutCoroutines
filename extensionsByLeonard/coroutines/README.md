# Ahmets Coroutinen-Lernprojekt

## Lernziele
Nach diesem Projekt verstehst du:
- Wie setjmp() und longjmp() funktionieren
- Wie man Coroutinen implementiert
- Wie man einen einfachen Scheduler baut
- Cooperative Multitasking

## Reihenfolge der Übungen

1. **step1_setjmp_basics.c** - Grundlagen von setjmp/longjmp verstehen
2. **step2_simple_coroutine.c** - Erste einfache Coroutine bauen
3. **step3_coroutine_lib.c/h** - Vollständige Coroutinen-Bibliothek
4. **step4_producer_consumer.c** - Cooles Programm: Producer-Consumer Pattern
5. **step5_game_engine.c** - Finales Projekt: Mini Game Engine mit Coroutinen!

## Kompilieren
```bash
# Für Windows mit MinGW/MSYS2:
gcc -o step1 step1_setjmp_basics.c
gcc -o step2 step2_simple_coroutine.c
gcc -o step3 step3_coroutine_lib.c step4_producer_consumer.c
gcc -o game step3_coroutine_lib.c step5_game_engine.c

# Für Linux:
gcc -o step1 step1_setjmp_basics.c
gcc -o step2 step2_simple_coroutine.c
gcc -o step3 step3_coroutine_lib.c step4_producer_consumer.c
gcc -o game step3_coroutine_lib.c step5_game_engine.c
```

## Tipps
- Lies die Kommentare sorgfältig
- Teste nach jedem TODO
- Experimentiere mit dem Code!
