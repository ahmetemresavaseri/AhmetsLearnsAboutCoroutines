/*
 * STEP 4: Producer-Consumer mit Coroutinen
 *
 * Ein praktisches Beispiel: Producer erzeugt Daten, Consumer verarbeitet sie.
 * Beide laufen "gleichzeitig" durch Coroutinen!
 *
 * Dies ist ähnlich zum Decompressor/Lexer Beispiel aus den Folien!
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "step3_coroutine_lib.h"

// Globale Variablen für die Kommunikation
static coroutine_t *producer_co = NULL;
static coroutine_t *consumer_co = NULL;
static int shared_value = 0;

// ============================================================================
// TODO 1: Implementiere den Producer
// ============================================================================
void producer_function(void *arg) {
    printf("🏭 Producer startet!\n");

    // Produziere Zahlen von 1 bis 10
    for (int i = 1; i <= 10; i++) {
        printf("  [Producer] Erzeuge Zahl: %d\n", i);

        // TODO: Übergebe die Zahl an den Consumer
        // HINWEIS: Speichere i in shared_value und wechsle zum Consumer
        // DEINE LÖSUNG:
        shared_value = i;
        coroutine_switch(consumer_co, NULL);

        printf("  [Producer] Consumer hat %d verarbeitet\n", i);
    }

    // Signalisiere Ende mit -1
    shared_value = -1;
    coroutine_switch(consumer_co, NULL);

    printf("🏭 Producer fertig!\n");
}

// ============================================================================
// TODO 2: Implementiere den Consumer
// ============================================================================
void consumer_function(void *arg) {
    printf("🛒 Consumer startet!\n");

    while (1) {
        // TODO: Hole Daten vom Producer
        // HINWEIS: Wechsle zum Producer und lies dann shared_value
        // DEINE LÖSUNG:
        coroutine_switch(producer_co, NULL);

        // Prüfe ob fertig
        if (shared_value == -1) {
            printf("  [Consumer] Ende-Signal erhalten!\n");
            break;
        }

        // Verarbeite die Daten
        printf("  [Consumer] Verarbeite: %d -> Quadrat = %d\n",
               shared_value, shared_value * shared_value);
    }

    printf("🛒 Consumer fertig!\n");
}

// ============================================================================
// Bonus: Pipeline mit 3 Stages!
// ============================================================================
static coroutine_t *stage1_co = NULL;
static coroutine_t *stage2_co = NULL;
static coroutine_t *stage3_co = NULL;
static int pipeline_value = 0;

// TODO 3: Stage 1 - Generiert Zahlen
void pipeline_stage1(void *arg) {
    printf("\n🔵 Stage 1: Generator\n");

    for (int i = 1; i <= 5; i++) {
        printf("  Stage1: Generiere %d\n", i);
        pipeline_value = i;

        // TODO: Wechsle zu Stage 2
        // DEINE LÖSUNG:
        coroutine_switch(stage2_co, NULL);
    }

    pipeline_value = -1;
    coroutine_switch(stage2_co, NULL);
}

// TODO 4: Stage 2 - Verdoppelt die Zahl
void pipeline_stage2(void *arg) {
    printf("🟡 Stage 2: Verdoppler\n");

    while (1) {
        // TODO: Hole Daten von Stage 1
        // DEINE LÖSUNG:
        coroutine_switch(stage1_co, NULL);

        if (pipeline_value == -1) {
            coroutine_switch(stage3_co, NULL);
            break;
        }

        printf("  Stage2: Verdopple %d -> %d\n", pipeline_value, pipeline_value * 2);
        pipeline_value = pipeline_value * 2;

        // TODO: Gib an Stage 3 weiter
        // DEINE LÖSUNG:
        coroutine_switch(stage3_co, NULL);
    }
}

// TODO 5: Stage 3 - Addiert 10
void pipeline_stage3(void *arg) {
    printf("🟢 Stage 3: Addierer\n");

    while (1) {
        // TODO: Hole Daten von Stage 2
        // DEINE LÖSUNG:
        coroutine_switch(stage2_co, NULL);

        if (pipeline_value == -1) {
            break;
        }

        printf("  Stage3: Addiere 10 zu %d -> %d\n", pipeline_value, pipeline_value + 10);
        printf("  ✅ Finales Ergebnis: %d\n\n", pipeline_value + 10);
    }

    printf("🟢 Pipeline fertig!\n");
}

// ============================================================================
// Main
// ============================================================================
int main(void) {
    printf("╔════════════════════════════════════════════╗\n");
    printf("║  STEP 4: Producer-Consumer mit Coroutinen ║\n");
    printf("╚════════════════════════════════════════════╝\n\n");

    // Initialisiere die Bibliothek
    coroutine_init();

    // === Beispiel 1: Einfacher Producer-Consumer ===
    printf("=== Beispiel 1: Producer-Consumer ===\n\n");

    // TODO: Erstelle die Coroutinen
    producer_co = coroutine_create(producer_function, NULL);
    consumer_co = coroutine_create(consumer_function, NULL);

    if (!producer_co || !consumer_co) {
        fprintf(stderr, "Fehler beim Erstellen der Coroutinen!\n");
        return 1;
    }

    // Starte den Consumer (der holt sich dann Daten vom Producer)
    coroutine_switch(consumer_co, NULL);

    // Cleanup
    coroutine_free(producer_co);
    coroutine_free(consumer_co);

    printf("\n");

    // === Beispiel 2: 3-stufige Pipeline ===
    printf("=== Beispiel 2: 3-stufige Pipeline ===\n");
    printf("Stage1 -> generiert Zahl\n");
    printf("Stage2 -> verdoppelt\n");
    printf("Stage3 -> addiert 10\n\n");

    // TODO: Erstelle die Pipeline-Coroutinen
    stage1_co = coroutine_create(pipeline_stage1, NULL);
    stage2_co = coroutine_create(pipeline_stage2, NULL);
    stage3_co = coroutine_create(pipeline_stage3, NULL);

    if (!stage1_co || !stage2_co || !stage3_co) {
        fprintf(stderr, "Fehler beim Erstellen der Pipeline!\n");
        return 1;
    }

    // Starte die Pipeline bei Stage 3
    coroutine_switch(stage3_co, NULL);

    // Cleanup
    coroutine_free(stage1_co);
    coroutine_free(stage2_co);
    coroutine_free(stage3_co);

    printf("\n✨ Alles fertig! Du verstehst jetzt Producer-Consumer!\n");

    return 0;
}

/*
 * AUFGABEN:
 * 1. Führe das Programm aus und verstehe den Ablauf
 * 2. Beantworte:
 *    - Wie kommunizieren Producer und Consumer?
 *    - Wer entscheidet wann gewechselt wird?
 *    - Was ist der Vorteil gegenüber der "clumsy" Lösung aus den Folien?
 *
 * EXPERIMENTE:
 * - Füge eine 4. Stage zur Pipeline hinzu
 * - Implementiere einen "Filter" der nur gerade Zahlen durchlässt
 * - Baue einen Decompressor wie in den Folien!
 *
 * 🎓 Das ist genau wie das Decompressor/Lexer Beispiel aus Folie 12-16!
 */
