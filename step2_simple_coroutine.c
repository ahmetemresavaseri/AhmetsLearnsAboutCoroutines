/*
 * STEP 2: Einfache Coroutinen
 *
 * Was lernst du hier:
 * - Zwei Funktionen können sich gegenseitig "anrufen" ohne Return
 * - Jede speichert ihren Zustand und kann weitermachen wo sie aufgehört hat
 * - Das ist das Grundprinzip von Coroutinen!
 */

#include <stdio.h>
#include <setjmp.h>

// Zwei Coroutinen brauchen jeweils einen gespeicherten Zustand
static jmp_buf coroutine_a_state;
static jmp_buf coroutine_b_state;

// Welche Coroutine läuft gerade?
typedef enum { COROUTINE_A, COROUTINE_B } ActiveCoroutine;
static ActiveCoroutine current = COROUTINE_A;

// TODO 1: Implementiere die Switch-Funktion
void switch_to_other(void) {
    printf("    [Switching...]\n");

    if (current == COROUTINE_A) {
        // Speichere Zustand von A, springe zu B
        // TODO: Vervollständige den Code
        if (setjmp(coroutine_a_state) == 0) {
            current = COROUTINE_B;
            longjmp(coroutine_b_state, 1);
        }
        // Wenn wir hier ankommen, sind wir von B zurückgekommen
    } else {
        // Speichere Zustand von B, springe zu A
        // TODO: Vervollständige den Code (analog zu oben)
        // DEINE LÖSUNG:
        if (setjmp(coroutine_b_state) == 0) {
            current = COROUTINE_A;
            longjmp(coroutine_a_state, 1);
        }
    }
}

// Coroutine A: Zählt von 1 bis 5
void coroutine_a_function(void) {
    printf("\n>>> Coroutine A startet!\n");

    for (int i = 1; i <= 5; i++) {
        printf("  A: Zähle %d\n", i);

        // TODO 2: Wechsle hier zu Coroutine B
        // DEINE LÖSUNG:
        switch_to_other();

        printf("  A: Zurück bei %d\n", i);
    }

    printf(">>> Coroutine A fertig!\n");
}

// Coroutine B: Zählt von 10 bis 14
void coroutine_b_function(void) {
    printf("\n>>> Coroutine B startet!\n");

    for (int i = 10; i <= 14; i++) {
        printf("  B: Zähle %d\n", i);

        // TODO 3: Wechsle hier zu Coroutine A
        // DEINE LÖSUNG:
        switch_to_other();

        printf("  B: Zurück bei %d\n", i);
    }

    printf(">>> Coroutine B fertig!\n");
}

int main(void) {
    printf("=== STEP 2: Einfache Coroutinen ===\n");
    printf("Wir haben zwei Funktionen die sich abwechseln!\n");

    // Setup: Initialisiere Coroutine B
    // (A ist bereits aktiv, also brauchen wir nur B zu initialisieren)
    if (setjmp(coroutine_b_state) == 0) {
        // Erster Durchlauf: Starte A
        coroutine_a_function();
    } else {
        // Hierhin springen wir von A
        coroutine_b_function();
    }

    printf("\n=== Fertig! ===\n");
    printf("Du hast gesehen: Beide Funktionen laufen 'gleichzeitig',\n");
    printf("indem sie sich abwechseln (cooperative multitasking)!\n");

    return 0;
}

/*
 * AUFGABEN:
 * 1. Führe das Programm aus und beobachte die Ausgabe
 * 2. Beantworte:
 *    - In welcher Reihenfolge werden die Zahlen ausgegeben?
 *    - Wie oft wechseln die Coroutinen?
 *    - Was passiert mit den lokalen Variablen (i)?
 *
 * EXPERIMENTE:
 * - Füge eine dritte Coroutine C hinzu
 * - Ändere die Zählbereiche
 * - Was passiert wenn nur eine Coroutine switch_to_other() aufruft?
 */
