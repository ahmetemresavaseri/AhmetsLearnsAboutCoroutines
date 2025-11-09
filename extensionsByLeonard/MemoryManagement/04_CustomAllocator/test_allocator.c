#include "allocator.h"
#include <stdio.h>
#include <string.h>

void test_basic_allocation() {
    printf("\n=== Test: Basic Allocation ===\n");
    allocator_init(1024);

    void* p1 = my_malloc(64);
    void* p2 = my_malloc(128);
    void* p3 = my_malloc(32);

    printf("Allocated 3 blocks\n");
    print_memory_map();

    my_free(p2);
    printf("\nFreed middle block\n");
    print_memory_map();

    allocator_destroy();
}

void test_coalescing() {
    printf("\n=== Test: Coalescing ===\n");
    allocator_init(1024);

    void* p1 = my_malloc(64);
    void* p2 = my_malloc(64);
    void* p3 = my_malloc(64);

    printf("Allocated 3 adjacent blocks\n");
    print_memory_map();

    my_free(p1);
    my_free(p3);
    printf("\nFreed first and third blocks\n");
    print_memory_map();

    my_free(p2);
    printf("\nFreed middle block (should coalesce all)\n");
    print_memory_map();

    allocator_destroy();
}

void test_fragmentation() {
    printf("\n=== Test: Fragmentation ===\n");
    allocator_init(1024);

    void* blocks[10];

    // Allocate 10 small blocks
    for (int i = 0; i < 10; i++) {
        blocks[i] = my_malloc(32);
    }

    // Free every other block
    for (int i = 0; i < 10; i += 2) {
        my_free(blocks[i]);
    }

    printf("Fragmented memory (every other block free)\n");
    print_memory_map();

    // Try to allocate a large block
    void* large = my_malloc(256);
    if (large == NULL) {
        printf("Cannot allocate 256 bytes due to fragmentation!\n");
    } else {
        printf("Successfully allocated large block\n");
    }

    allocator_destroy();
}

void test_out_of_memory() {
    printf("\n=== Test: Out of Memory ===\n");
    allocator_init(256);

    void* p1 = my_malloc(128);
    void* p2 = my_malloc(128);

    printf("Allocated entire pool\n");

    void* p3 = my_malloc(64);
    if (p3 == NULL) {
        printf("Correctly returned NULL for out-of-memory\n");
    } else {
        printf("ERROR: Should have failed!\n");
    }

    allocator_destroy();
}

void test_custom() {
    printf("\n=== Custom Tests ===\n");
    printf("Add your own test cases here!\n");
}

int main() {
    printf("========================================\n");
    printf("  Custom Allocator Test Suite\n");
    printf("========================================\n");

    test_basic_allocation();
    test_coalescing();
    test_fragmentation();
    test_out_of_memory();
    test_custom();

    printf("\n========================================\n");
    printf("  Tests Complete\n");
    printf("========================================\n");

    return 0;
}
