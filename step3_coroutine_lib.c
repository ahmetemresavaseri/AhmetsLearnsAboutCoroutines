/*
 * STEP 3: Coroutinen-Bibliothek Implementation
 *
 * Hier implementieren wir die vollständige Bibliothek!
 */

#include "step3_coroutine_lib.h"
#include <stdio.h>
#include <stdlib.h>
#include <setjmp.h>
#include <stdint.h>
#include <string.h>

#define COROUTINE_STACK_SIZE (64 * 1024)  // 64 KB Stack

// Die Coroutine-Struktur
struct coroutine {
    void *stack;                  // Eigener Stack für diese Coroutine
    jmp_buf env;                  // Gespeicherter Zustand (Register, Stack-Pointer, etc.)
    coroutine_func_t start_func;  // Start-Funktion
    void *arg;                    // Argument für die Start-Funktion
    int finished;                 // Flag: Ist die Coroutine fertig?
};

// Globaler State
static coroutine_t *current_coroutine = NULL;
static coroutine_t *main_coroutine = NULL;

// Forward declaration
static void coroutine_entry_point(void);

// ============================================================================
// TODO 1: Implementiere coroutine_init()
// ============================================================================
void coroutine_init(void) {
    if (main_coroutine != NULL) {
        return;  // Schon initialisiert
    }

    // Erstelle eine Coroutine für den Main-Thread
    // HINWEIS: Main braucht keinen eigenen Stack, verwendet den echten Stack
    main_coroutine = (coroutine_t*)calloc(1, sizeof(coroutine_t));
    if (!main_coroutine) {
        fprintf(stderr, "Fehler: Kann Main-Coroutine nicht erstellen!\n");
        exit(1);
    }

    // TODO: Setze current_coroutine auf main_coroutine
    // DEINE LÖSUNG:
    current_coroutine = main_coroutine;

    // Speichere den initialen Zustand
    setjmp(main_coroutine->env);
}

// ============================================================================
// TODO 2: Implementiere coroutine_create()
// ============================================================================
coroutine_t* coroutine_create(coroutine_func_t func, void *arg) {
    // Alloziere Speicher für die Coroutine-Struktur
    coroutine_t *co = (coroutine_t*)calloc(1, sizeof(coroutine_t));
    if (!co) return NULL;

    // TODO: Alloziere Stack für die Coroutine
    // HINWEIS: Verwende malloc() oder calloc()
    // DEINE LÖSUNG:
    co->stack = calloc(1, COROUTINE_STACK_SIZE);
    if (!co->stack) {
        free(co);
        return NULL;
    }

    // Speichere die Start-Funktion und das Argument
    co->start_func = func;
    co->arg = arg;
    co->finished = 0;

    // Initialisiere den jmp_buf
    setjmp(co->env);

    // MAGIC: Setze Stack-Pointer und Instruction-Pointer
    // Dies ist platform-spezifisch! Für x86_64:
    // Index 6 = Stack Pointer (RSP)
    // Index 7 = Instruction Pointer (RIP)

#if defined(__x86_64__) || defined(_M_X64)
    // TODO: Setze den Stack-Pointer auf das Ende des Stacks
    // HINWEIS: Stack wächst nach unten!
    // DEINE LÖSUNG:
    co->env[0].__jmpbuf[6] = (long long)((char*)co->stack + COROUTINE_STACK_SIZE);

    // TODO: Setze den Instruction-Pointer auf coroutine_entry_point
    // DEINE LÖSUNG:
    co->env[0].__jmpbuf[7] = (long long)coroutine_entry_point;
#else
    #error "Nur x86_64 wird unterstützt - siehe Folien für andere Architekturen!"
#endif

    return co;
}

// ============================================================================
// TODO 3: Implementiere coroutine_switch()
// ============================================================================
void* coroutine_switch(coroutine_t *target, void *arg) {
    if (!target) {
        fprintf(stderr, "Fehler: Kann nicht zu NULL-Coroutine wechseln!\n");
        return NULL;
    }

    // Speichere das Argument in der Ziel-Coroutine
    target->arg = arg;

    // TODO: Implementiere den Context-Switch
    // HINWEIS:
    // 1. Speichere den aktuellen Zustand mit setjmp()
    // 2. Wenn setjmp() 0 zurückgibt: Wechsle zur Ziel-Coroutine
    // 3. Wenn setjmp() != 0: Wir sind von einer anderen Coroutine zurückgekehrt

    // DEINE LÖSUNG:
    if (setjmp(current_coroutine->env) == 0) {
        // Wechsle zur Ziel-Coroutine
        coroutine_t *prev = current_coroutine;
        current_coroutine = target;
        longjmp(target->env, 1);
    }

    // Hierhin kommen wir zurück, wenn eine andere Coroutine zu uns wechselt
    return current_coroutine->arg;
}

// ============================================================================
// TODO 4: Implementiere coroutine_exit()
// ============================================================================
void coroutine_exit(void *retval) {
    current_coroutine->finished = 1;
    current_coroutine->arg = retval;

    // TODO: Wechsle zurück zur Main-Coroutine
    // DEINE LÖSUNG:
    coroutine_switch(main_coroutine, retval);

    // Sollte nie hierhin kommen!
    fprintf(stderr, "FEHLER: Coroutine nach exit() fortgesetzt!\n");
    exit(1);
}

// ============================================================================
// coroutine_free() - Speicher freigeben
// ============================================================================
void coroutine_free(coroutine_t *co) {
    if (!co) return;
    if (co == main_coroutine) return;  // Main-Coroutine nicht freigeben!

    if (co->stack) {
        free(co->stack);
    }
    free(co);
}

// ============================================================================
// coroutine_main() - Gibt Main-Coroutine zurück
// ============================================================================
coroutine_t* coroutine_main(void) {
    return main_coroutine;
}

// ============================================================================
// coroutine_entry_point() - Wrapper für die Start-Funktion
// ============================================================================
static void coroutine_entry_point(void) {
    // Rufe die eigentliche Start-Funktion auf
    coroutine_t *co = current_coroutine;

    if (co->start_func) {
        co->start_func(co->arg);
    }

    // Wenn die Funktion zurückkehrt, beende die Coroutine
    coroutine_exit(NULL);
}

/*
 * VERSTEHE DEN CODE:
 *
 * 1. coroutine_create():
 *    - Alloziert einen eigenen Stack für die Coroutine
 *    - Setzt RSP (Stack Pointer) auf das Ende des Stacks
 *    - Setzt RIP (Instruction Pointer) auf coroutine_entry_point
 *
 * 2. coroutine_switch():
 *    - Speichert den aktuellen Zustand (alle Register!)
 *    - Wechselt zur Ziel-Coroutine
 *    - Kehrt zurück, wenn jemand zu uns zurückwechselt
 *
 * 3. coroutine_entry_point():
 *    - Wrapper der die echte Start-Funktion aufruft
 *    - Ruft automatisch coroutine_exit() auf wenn fertig
 *
 * Das ist genau wie in den Folien! 🎓
 */
