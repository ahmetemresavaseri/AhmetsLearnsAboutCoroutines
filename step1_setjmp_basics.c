/*
 * STEP 1: setjmp() und longjmp() Grundlagen
 *
 * Was lernst du hier:
 * - setjmp() speichert den aktuellen Stack-Zustand
 * - longjmp() springt zurück zu diesem gespeicherten Zustand
 * - setjmp() gibt beim ersten Aufruf 0 zurück
 * - Nach longjmp() gibt setjmp() einen anderen Wert zurück
 */

#include <stdio.h>
#include <setjmp.h>

static jmp_buf saved_state;
static int counter = 0;

// TODO 1: Diese Funktion soll longjmp() verwenden um zurück zu springen
void jump_back_function(void) {
    printf("  -> In jump_back_function, counter = %d\n", counter);
    counter++;

    if (counter < 3) {
        // TODO: Springe zurück zu saved_state und gib den Wert 'counter' zurück
        // Hinweis: longjmp(saved_state, ???);

        // DEINE LÖSUNG:
        longjmp(saved_state, counter);
    }

    printf("  -> Fertig mit springen!\n");
}

int main(void) {
    printf("=== STEP 1: setjmp/longjmp Basics ===\n\n");

    // TODO 2: Verstehe diesen Code
    // setjmp() speichert den Zustand und gibt 0 zurück beim ersten Mal
    int return_value = setjmp(saved_state);

    if (return_value == 0) {
        printf("Erster Aufruf von setjmp() - return value: %d\n", return_value);
        printf("Rufe jetzt jump_back_function() auf...\n\n");
        jump_back_function();
    } else {
        // Hierhin kommen wir nach longjmp()!
        printf("Nach longjmp() zurück - return value: %d\n", return_value);
        printf("Counter ist jetzt: %d\n\n", counter);

        // TODO 3: Was passiert, wenn wir jump_back_function() nochmal aufrufen?
        // Probiere es aus und beobachte!
        jump_back_function();
    }

    printf("\n=== Fertig! ===\n");
    printf("Du hast gelernt: setjmp() speichert einen Punkt im Code,\n");
    printf("zu dem wir mit longjmp() zurückspringen können!\n");

    return 0;
}

/*
 * AUFGABEN:
 * 1. Kompiliere und führe das Programm aus
 * 2. Beantworte diese Fragen:
 *    - Wie oft wird "In jump_back_function" geprinted?
 *    - Welche Werte hat return_value bei jedem Durchlauf?
 *    - Was passiert mit der Variable counter?
 *
 * EXPERIMENT:
 * - Ändere die Bedingung counter < 3 zu counter < 5
 * - Was passiert?
 */
