/*
 * STEP 3: Vollständige Coroutinen-Bibliothek
 *
 * Dies ist eine einfache aber vollständige Coroutinen-Implementation
 * basierend auf den Folien aus der Vorlesung.
 */

#ifndef COROUTINE_LIB_H
#define COROUTINE_LIB_H

#include <stddef.h>

// Opaque pointer zu einer Coroutine
typedef struct coroutine coroutine_t;

// Callback-Typ für Coroutine-Start-Funktion
typedef void (*coroutine_func_t)(void *arg);

/*
 * Initialisiere die Coroutinen-Bibliothek.
 * MUSS aufgerufen werden bevor andere Funktionen benutzt werden!
 */
void coroutine_init(void);

/*
 * Erstelle eine neue Coroutine.
 *
 * func: Die Funktion die ausgeführt werden soll
 * arg:  Argument das an die Funktion übergeben wird
 *
 * Returns: Pointer zur neuen Coroutine oder NULL bei Fehler
 */
coroutine_t* coroutine_create(coroutine_func_t func, void *arg);

/*
 * Wechsle zu einer anderen Coroutine.
 *
 * target: Die Ziel-Coroutine
 * arg:    Optionales Argument das übergeben wird
 *
 * Returns: Das Argument das von der anderen Coroutine übergeben wurde
 */
void* coroutine_switch(coroutine_t *target, void *arg);

/*
 * Beende die aktuelle Coroutine und wechsle zurück zur Main-Coroutine.
 *
 * retval: Optionaler Rückgabewert
 */
void coroutine_exit(void *retval);

/*
 * Gib den Speicher einer Coroutine frei.
 */
void coroutine_free(coroutine_t *co);

/*
 * Hilfsfunktion: Gib die Main-Coroutine zurück.
 * Nützlich um zurück zum Hauptprogramm zu springen.
 */
coroutine_t* coroutine_main(void);

#endif /* COROUTINE_LIB_H */
