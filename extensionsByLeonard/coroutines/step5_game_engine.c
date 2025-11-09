/*
 * STEP 5: Mini Game Engine mit Coroutinen! 🎮
 *
 * Ein cooles Programm: Ein einfaches Spiel mit mehreren NPCs (Non-Player Characters),
 * die alle "gleichzeitig" laufen und ihre eigenen Aktionen ausführen.
 *
 * Das zeigt die Power von Coroutinen: Jeder NPC kann in einer einfachen
 * Schleife programmiert werden, ohne komplizierte State-Machines!
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "step3_coroutine_lib.h"

// ============================================================================
// Game State
// ============================================================================
typedef struct {
    char *name;
    int health;
    int x, y;           // Position
    int alive;
    coroutine_t *co;
} Entity;

#define MAX_ENTITIES 10
static Entity entities[MAX_ENTITIES];
static int entity_count = 0;
static int game_tick = 0;

// ============================================================================
// Game Helper Functions
// ============================================================================

// Füge eine Entity hinzu
Entity* add_entity(const char *name, int x, int y, int health) {
    if (entity_count >= MAX_ENTITIES) return NULL;

    Entity *e = &entities[entity_count++];
    e->name = strdup(name);
    e->health = health;
    e->x = x;
    e->y = y;
    e->alive = 1;
    e->co = NULL;
    return e;
}

// Zeige Game State
void show_game_state(void) {
    printf("\n┌─────────── TICK %d ───────────┐\n", game_tick);
    for (int i = 0; i < entity_count; i++) {
        Entity *e = &entities[i];
        if (e->alive) {
            printf("│ %s: HP=%d, Pos=(%d,%d)%*s│\n",
                   e->name, e->health, e->x, e->y,
                   (int)(20 - strlen(e->name)), "");
        }
    }
    printf("└────────────────────────────────┘\n");
}

// Warte N Ticks (cooperative yield!)
void wait_ticks(int n) {
    for (int i = 0; i < n; i++) {
        coroutine_switch(coroutine_main(), NULL);
    }
}

// Zufallszahl zwischen min und max
int random_range(int min, int max) {
    return min + rand() % (max - min + 1);
}

// ============================================================================
// TODO 1: Implementiere einen Wandering NPC
// ============================================================================
void npc_wanderer(void *arg) {
    Entity *self = (Entity*)arg;

    printf("🚶 %s: Ich fange an zu wandern!\n", self->name);
    wait_ticks(1);

    for (int i = 0; i < 5; i++) {
        // TODO: Bewege den NPC in eine zufällige Richtung
        // DEINE LÖSUNG:
        int dx = random_range(-1, 1);
        int dy = random_range(-1, 1);
        self->x += dx;
        self->y += dy;

        printf("  %s: Bewege mich zu (%d, %d)\n", self->name, self->x, self->y);

        // TODO: Warte 2-4 Ticks
        // DEINE LÖSUNG:
        wait_ticks(random_range(2, 4));
    }

    printf("🚶 %s: Ich bin müde und ruhe mich aus.\n", self->name);
}

// ============================================================================
// TODO 2: Implementiere einen Guard NPC
// ============================================================================
void npc_guard(void *arg) {
    Entity *self = (Entity*)arg;

    printf("💂 %s: Ich bewache diesen Bereich!\n", self->name);
    wait_ticks(1);

    int patrol_points[4][2] = {{0,0}, {5,0}, {5,5}, {0,5}};
    int point = 0;

    while (1) {
        // TODO: Patrouilliere zwischen den Punkten
        // DEINE LÖSUNG:
        int target_x = patrol_points[point][0];
        int target_y = patrol_points[point][1];

        printf("  %s: Patrouilliere zu (%d, %d)\n", self->name, target_x, target_y);
        self->x = target_x;
        self->y = target_y;

        point = (point + 1) % 4;

        // TODO: Warte 3 Ticks
        // DEINE LÖSUNG:
        wait_ticks(3);

        // Nach 4 Runden aufhören
        if (point == 0 && game_tick > 12) break;
    }

    printf("💂 %s: Schichtwechsel!\n", self->name);
}

// ============================================================================
// TODO 3: Implementiere einen Healer NPC
// ============================================================================
void npc_healer(void *arg) {
    Entity *self = (Entity*)arg;

    printf("⚕️  %s: Ich heile verwundete Charaktere!\n", self->name);
    wait_ticks(2);

    for (int round = 0; round < 3; round++) {
        printf("  %s: Suche nach Verletzten...\n", self->name);

        // TODO: Finde eine verletzte Entity und heile sie
        // DEINE LÖSUNG:
        for (int i = 0; i < entity_count; i++) {
            Entity *e = &entities[i];
            if (e->alive && e != self && e->health < 100) {
                int heal_amount = random_range(10, 30);
                e->health += heal_amount;
                if (e->health > 100) e->health = 100;

                printf("  %s: Heile %s für %d HP!\n", self->name, e->name, heal_amount);
                break;
            }
        }

        // TODO: Warte 4 Ticks
        // DEINE LÖSUNG:
        wait_ticks(4);
    }

    printf("⚕️  %s: Meine Arbeit ist getan!\n", self->name);
}

// ============================================================================
// TODO 4: Implementiere einen Merchant NPC
// ============================================================================
void npc_merchant(void *arg) {
    Entity *self = (Entity*)arg;

    printf("🏪 %s: Kommt her für die besten Deals!\n", self->name);
    wait_ticks(1);

    const char *items[] = {"Schwert", "Schild", "Trank", "Rüstung"};

    for (int i = 0; i < 4; i++) {
        // TODO: Verkaufe zufällige Items
        // DEINE LÖSUNG:
        int item_idx = random_range(0, 3);
        int price = random_range(10, 100);

        printf("  %s: Verkaufe %s für %d Gold!\n", self->name, items[item_idx], price);

        // TODO: Warte 2-3 Ticks
        // DEINE LÖSUNG:
        wait_ticks(random_range(2, 3));
    }

    printf("🏪 %s: Geschäft geschlossen für heute!\n", self->name);
}

// ============================================================================
// TODO 5: Implementiere einen Quest Giver NPC
// ============================================================================
void npc_questgiver(void *arg) {
    Entity *self = (Entity*)arg;

    printf("📜 %s: Ich habe Quests für mutige Abenteurer!\n", self->name);
    wait_ticks(3);

    const char *quests[] = {
        "Töte 5 Goblins",
        "Sammle 10 Kräuter",
        "Finde die verlorene Krone"
    };

    for (int i = 0; i < 3; i++) {
        // TODO: Gib eine Quest aus
        // DEINE LÖSUNG:
        printf("  %s: Neue Quest - %s\n", self->name, quests[i]);

        wait_ticks(5);

        printf("  %s: Quest abgeschlossen! Belohnung: %d XP\n",
               self->name, random_range(50, 200));

        // TODO: Warte 2 Ticks
        // DEINE LÖSUNG:
        wait_ticks(2);
    }

    printf("📜 %s: Komm später wieder für mehr Quests!\n", self->name);
}

// ============================================================================
// Main Game Loop
// ============================================================================
int main(void) {
    printf("╔════════════════════════════════════════════╗\n");
    printf("║     STEP 5: Mini Game Engine 🎮            ║\n");
    printf("║     Mit Coroutinen!                        ║\n");
    printf("╚════════════════════════════════════════════╝\n\n");

    srand(time(NULL));
    coroutine_init();

    // TODO: Erstelle verschiedene NPCs
    Entity *wanderer = add_entity("Bob der Wanderer", 2, 2, 80);
    Entity *guard = add_entity("Wache Klaus", 0, 0, 100);
    Entity *healer = add_entity("Heilerin Anna", 3, 3, 100);
    Entity *merchant = add_entity("Händler Fritz", 4, 4, 100);
    Entity *questgiver = add_entity("Questgeber Hans", 1, 1, 100);

    // TODO: Erstelle Coroutinen für alle NPCs
    // DEINE LÖSUNG:
    wanderer->co = coroutine_create(npc_wanderer, wanderer);
    guard->co = coroutine_create(npc_guard, guard);
    healer->co = coroutine_create(npc_healer, healer);
    merchant->co = coroutine_create(npc_merchant, merchant);
    questgiver->co = coroutine_create(npc_questgiver, questgiver);

    printf("🎮 Game startet! Drücke Enter für jeden Tick...\n\n");

    // Main Game Loop
    for (game_tick = 0; game_tick < 20; game_tick++) {
        show_game_state();

        // TODO: Update alle NPCs (ein "Tick" für jeden)
        // DEINE LÖSUNG:
        for (int i = 0; i < entity_count; i++) {
            Entity *e = &entities[i];
            if (e->alive && e->co) {
                coroutine_switch(e->co, NULL);
            }
        }

        // Warte auf Eingabe (oder automatisch weiter)
        // getchar();  // Uncomment für manuelles Stepping
        printf("\n");
    }

    printf("\n");
    printf("╔════════════════════════════════════════════╗\n");
    printf("║  🎉 Game Over! Du hast es geschafft! 🎉    ║\n");
    printf("╚════════════════════════════════════════════╝\n\n");

    printf("🎓 Was du gelernt hast:\n");
    printf("   ✅ Jeder NPC hat seinen eigenen 'Thread' (Coroutine)\n");
    printf("   ✅ Kein kompliziertes State-Machine-Programming!\n");
    printf("   ✅ Einfacher, lesbarer Code für komplexes Verhalten\n");
    printf("   ✅ Cooperative Multitasking in Action!\n\n");

    // Cleanup
    for (int i = 0; i < entity_count; i++) {
        if (entities[i].co) {
            coroutine_free(entities[i].co);
        }
        free(entities[i].name);
    }

    return 0;
}

/*
 * 🎮 CONGRATULATIONS! 🎮
 *
 * Du hast jetzt:
 * ✅ setjmp/longjmp verstanden
 * ✅ Coroutinen implementiert
 * ✅ Ein vollständiges Game-Engine-Beispiel geschrieben!
 *
 * EXPERIMENTE:
 * - Füge einen "Monster" NPC hinzu, der Spieler angreift
 * - Implementiere Kollisionserkennung
 * - Füge ein Inventar-System hinzu
 * - Mache ein echtes Text-Adventure daraus!
 *
 * Du verstehst jetzt das Grundprinzip von:
 * - Goroutines (Go)
 * - async/await (JavaScript, Python, C#)
 * - Threads (ohne Preemption)
 * - Game Engine Entity Systems
 *
 * Das ist die Grundlage für ALLE modernen Concurrency-Systeme! 🚀
 */
