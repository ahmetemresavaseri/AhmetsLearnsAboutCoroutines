#include <stdio.h>
#include <stddef.h>

// TODO: Analyze these structures

struct Unoptimized {
    char c1;     // 1 byte
    int i;       // 4 bytes
    char c2;     // 1 byte
    double d;    // 8 bytes
    short s;     // 2 bytes
};

struct Optimized {
    // TODO: Reorder the same members to minimize total size
    // Hint: Put largest members first
};

struct Packed {
    char c1;
    int i;
    char c2;
    double d;
    short s;
} __attribute__((packed));  // GCC packed attribute

void print_struct_info() {
    printf("=== Structure Sizes ===\n");

    printf("\nUnoptimized struct:\n");
    printf("  Size: %zu bytes\n", sizeof(struct Unoptimized));
    printf("  Offsets:\n");
    printf("    c1: %zu\n", offsetof(struct Unoptimized, c1));
    printf("    i:  %zu\n", offsetof(struct Unoptimized, i));
    printf("    c2: %zu\n", offsetof(struct Unoptimized, c2));
    printf("    d:  %zu\n", offsetof(struct Unoptimized, d));
    printf("    s:  %zu\n", offsetof(struct Unoptimized, s));

    // TODO: Print info for Optimized struct

    printf("\nPacked struct:\n");
    printf("  Size: %zu bytes\n", sizeof(struct Packed));
    printf("  (No padding - potentially slower access!)\n");
}

void print_type_alignments() {
    printf("\n=== Type Alignments ===\n");
    printf("char:   %zu bytes\n", _Alignof(char));
    printf("short:  %zu bytes\n", _Alignof(short));
    printf("int:    %zu bytes\n", _Alignof(int));
    printf("long:   %zu bytes\n", _Alignof(long));
    printf("float:  %zu bytes\n", _Alignof(float));
    printf("double: %zu bytes\n", _Alignof(double));
    printf("void*:  %zu bytes\n", _Alignof(void*));
}

// TODO: Create your own struct examples and analyze them

struct Example1 {
    // Design a struct with lots of padding
};

struct Example2 {
    // Optimize Example1's layout
};

void analyze_custom_structs() {
    printf("\n=== Custom Struct Analysis ===\n");
    // TODO: Print sizes and offsets of your custom structs
    printf("(Implement your own examples here)\n");
}

// CHALLENGE: Implement a function to calculate padding in a struct
size_t calculate_padding(size_t current_offset, size_t alignment) {
    // TODO: Implement this
    // Formula: If current_offset is not aligned to 'alignment',
    // return how many bytes of padding are needed
    return 0;
}

void test_alignment_calculation() {
    printf("\n=== Alignment Calculation Test ===\n");

    // Example: If we're at offset 1 and need 4-byte alignment
    size_t padding = calculate_padding(1, 4);
    printf("Offset 1, need 4-byte alignment: %zu bytes padding\n", padding);
    printf("Expected: 3 bytes\n");

    // TODO: Add more test cases
}

int main() {
    printf("Memory Alignment and Padding\n");
    printf("============================\n");

    print_struct_info();
    print_type_alignments();
    analyze_custom_structs();
    test_alignment_calculation();

    printf("\n=== Key Takeaways ===\n");
    printf("1. Alignment requirements ensure efficient memory access\n");
    printf("2. Compilers add padding to satisfy alignment\n");
    printf("3. Reordering struct members can reduce memory usage\n");
    printf("4. Packed structs save space but may be slower\n");

    return 0;
}
