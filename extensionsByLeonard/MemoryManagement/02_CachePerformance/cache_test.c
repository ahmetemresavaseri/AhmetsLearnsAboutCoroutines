#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 2000
#define COLS 2000
#define ARRAY_SIZE 10000000

// TODO: Implement row-major traversal
long sum_row_major(int** matrix, int rows, int cols) {
    long sum = 0;
    // Your implementation here
    // Hint: for (i = 0; i < rows; i++) for (j = 0; j < cols; j++)
    return sum;
}

// TODO: Implement column-major traversal
long sum_column_major(int** matrix, int rows, int cols) {
    long sum = 0;
    // Your implementation here
    // Hint: for (j = 0; j < cols; j++) for (i = 0; i < rows; i++)
    return sum;
}

// Array of Structures
typedef struct {
    int x, y, z;
} Point_AoS;

// Structure of Arrays
typedef struct {
    int* x;
    int* y;
    int* z;
} Points_SoA;

// TODO: Implement sum of x coordinates using AoS
long sum_x_aos(Point_AoS* points, int n) {
    long sum = 0;
    // Your implementation here
    return sum;
}

// TODO: Implement sum of x coordinates using SoA
long sum_x_soa(Points_SoA* points, int n) {
    long sum = 0;
    // Your implementation here
    return sum;
}

void test_matrix_traversal() {
    printf("=== Matrix Traversal Test ===\n");

    // Allocate matrix
    int** matrix = malloc(ROWS * sizeof(int*));
    for (int i = 0; i < ROWS; i++) {
        matrix[i] = malloc(COLS * sizeof(int));
        for (int j = 0; j < COLS; j++) {
            matrix[i][j] = 1;
        }
    }

    // Row-major test
    clock_t start = clock();
    long sum1 = sum_row_major(matrix, ROWS, COLS);
    clock_t end = clock();
    double time_row = ((double)(end - start)) / CLOCKS_PER_SEC;

    // Column-major test
    start = clock();
    long sum2 = sum_column_major(matrix, ROWS, COLS);
    end = clock();
    double time_col = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("Row-major time: %.6f seconds\n", time_row);
    printf("Column-major time: %.6f seconds\n", time_col);
    printf("Speedup: %.2fx\n", time_col / time_row);

    // Cleanup
    for (int i = 0; i < ROWS; i++) {
        free(matrix[i]);
    }
    free(matrix);
}

void test_aos_vs_soa() {
    printf("\n=== AoS vs SoA Test ===\n");

    // Allocate AoS
    Point_AoS* aos = malloc(ARRAY_SIZE * sizeof(Point_AoS));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        aos[i].x = i;
        aos[i].y = i * 2;
        aos[i].z = i * 3;
    }

    // Allocate SoA
    Points_SoA soa;
    soa.x = malloc(ARRAY_SIZE * sizeof(int));
    soa.y = malloc(ARRAY_SIZE * sizeof(int));
    soa.z = malloc(ARRAY_SIZE * sizeof(int));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        soa.x[i] = i;
        soa.y[i] = i * 2;
        soa.z[i] = i * 3;
    }

    // Test AoS
    clock_t start = clock();
    long sum_aos = sum_x_aos(aos, ARRAY_SIZE);
    clock_t end = clock();
    double time_aos = ((double)(end - start)) / CLOCKS_PER_SEC;

    // Test SoA
    start = clock();
    long sum_soa = sum_x_soa(&soa, ARRAY_SIZE);
    end = clock();
    double time_soa = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("AoS time: %.6f seconds\n", time_aos);
    printf("SoA time: %.6f seconds\n", time_soa);
    printf("Speedup: %.2fx\n", time_aos / time_soa);

    // Cleanup
    free(aos);
    free(soa.x);
    free(soa.y);
    free(soa.z);
}

void test_struct_alignment() {
    printf("\n=== Structure Alignment ===\n");

    struct BadlyAligned {
        char c1;
        int i;
        char c2;
    };

    struct WellAligned {
        int i;
        char c1;
        char c2;
    };

    printf("Badly aligned struct size: %zu bytes\n", sizeof(struct BadlyAligned));
    printf("Well aligned struct size: %zu bytes\n", sizeof(struct WellAligned));
    printf("Expected well-aligned size: %zu bytes\n", sizeof(int) + 2 * sizeof(char));
    printf("Note: Padding is added for alignment!\n");
}

int main() {
    printf("Cache Performance Testing\n");
    printf("==========================\n\n");

    test_matrix_traversal();
    test_aos_vs_soa();
    test_struct_alignment();

    printf("\nTry compiling with -O0 and -O3 to see optimization effects!\n");
    return 0;
}
