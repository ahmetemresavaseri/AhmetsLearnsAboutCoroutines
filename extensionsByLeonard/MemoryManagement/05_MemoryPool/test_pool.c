#include "memory_pool.h"
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

typedef struct GameObject {
    int id;
    float x, y, z;
    int health;
} GameObject;

void test_basic_operations() {
    printf("\n=== Test: Basic Operations ===\n");

    MemoryPool* pool = pool_create(sizeof(GameObject), 10);

    printf("Created pool for 10 GameObjects\n");
    printf("Available: %zu\n", pool_available(pool));

    GameObject* obj1 = (GameObject*)pool_alloc(pool);
    GameObject* obj2 = (GameObject*)pool_alloc(pool);
    GameObject* obj3 = (GameObject*)pool_alloc(pool);

    if (obj1) obj1->id = 1;
    if (obj2) obj2->id = 2;
    if (obj3) obj3->id = 3;

    printf("Allocated 3 objects\n");
    printf("Available: %zu\n", pool_available(pool));

    pool_free(pool, obj2);
    printf("Freed 1 object\n");
    printf("Available: %zu\n", pool_available(pool));

    pool_destroy(pool);
}

void test_full_pool() {
    printf("\n=== Test: Pool Full ===\n");

    MemoryPool* pool = pool_create(64, 5);

    void* blocks[5];
    for (int i = 0; i < 5; i++) {
        blocks[i] = pool_alloc(pool);
        printf("Allocated block %d\n", i);
    }

    printf("Pool full? %s\n", pool_is_full(pool) ? "YES" : "NO");

    void* extra = pool_alloc(pool);
    if (extra == NULL) {
        printf("Correctly returned NULL when full\n");
    }

    // Free some and reallocate
    pool_free(pool, blocks[0]);
    pool_free(pool, blocks[1]);

    printf("Freed 2 blocks, available: %zu\n", pool_available(pool));

    pool_destroy(pool);
}

void test_performance() {
    printf("\n=== Test: Performance Comparison ===\n");

    const int ITERATIONS = 100000;
    MemoryPool* pool = pool_create(sizeof(GameObject), ITERATIONS);

    // Test pool allocation
    clock_t start = clock();
    for (int i = 0; i < ITERATIONS; i++) {
        void* ptr = pool_alloc(pool);
        pool_free(pool, ptr);
    }
    clock_t end = clock();
    double pool_time = ((double)(end - start)) / CLOCKS_PER_SEC;

    // Test malloc/free
    start = clock();
    for (int i = 0; i < ITERATIONS; i++) {
        void* ptr = malloc(sizeof(GameObject));
        free(ptr);
    }
    end = clock();
    double malloc_time = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("Pool alloc/free: %.6f seconds\n", pool_time);
    printf("malloc/free:     %.6f seconds\n", malloc_time);
    printf("Speedup:         %.2fx\n", malloc_time / pool_time);

    pool_destroy(pool);
}

void test_game_simulation() {
    printf("\n=== Test: Game Object Simulation ===\n");

    MemoryPool* pool = pool_create(sizeof(GameObject), 100);
    GameObject* objects[100];
    int obj_count = 0;

    // Spawn objects
    for (int i = 0; i < 50; i++) {
        objects[obj_count] = (GameObject*)pool_alloc(pool);
        if (objects[obj_count]) {
            objects[obj_count]->id = i;
            objects[obj_count]->health = 100;
            obj_count++;
        }
    }

    printf("Spawned %d game objects\n", obj_count);
    pool_print_stats(pool);

    // Destroy some objects
    for (int i = 0; i < 20; i++) {
        pool_free(pool, objects[i]);
    }
    obj_count -= 20;

    printf("\nAfter destroying 20 objects:\n");
    pool_print_stats(pool);

    pool_destroy(pool);
}

void test_custom() {
    printf("\n=== Custom Tests ===\n");
    printf("Add your own test cases!\n");
}

int main() {
    printf("========================================\n");
    printf("  Memory Pool Test Suite\n");
    printf("========================================\n");

    test_basic_operations();
    test_full_pool();
    test_performance();
    test_game_simulation();
    test_custom();

    printf("\n========================================\n");
    printf("  Tests Complete\n");
    printf("========================================\n");

    return 0;
}
