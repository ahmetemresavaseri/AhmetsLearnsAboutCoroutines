#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// This program has intentional memory leaks - find and fix them!

char* create_string(const char* text) {
    char* str = malloc(strlen(text) + 1);
    strcpy(str, text);
    return str;
}

void leak_type1() {
    // Leak Type 1: Simple missing free
    int* numbers = malloc(10 * sizeof(int));
    numbers[0] = 42;
    printf("Number: %d\n", numbers[0]);
    // TODO: Fix this leak!
}

void leak_type2() {
    // Leak Type 2: Losing pointer before freeing
    char* str = malloc(100);
    strcpy(str, "Hello");
    str = malloc(100);  // Lost the previous pointer!
    strcpy(str, "World");
    free(str);
    // TODO: Fix this leak!
}

void leak_type3() {
    // Leak Type 3: Not freeing on error path
    int* data = malloc(1000 * sizeof(int));
    if (data == NULL) {
        return;
    }

    char* name = malloc(50);
    if (name == NULL) {
        return;  // Forgot to free data!
    }

    free(name);
    free(data);
}

struct Person {
    char* name;
    int age;
};

struct Person* create_person(const char* name, int age) {
    struct Person* p = malloc(sizeof(struct Person));
    p->name = malloc(strlen(name) + 1);
    strcpy(p->name, name);
    p->age = age;
    return p;
}

void leak_type4() {
    // Leak Type 4: Not freeing nested allocations
    struct Person* p = create_person("Alice", 30);
    printf("%s is %d years old\n", p->name, p->age);
    free(p);  // What about p->name?
    // TODO: Fix this leak!
}

int main() {
    printf("Running leaky program...\n");
    printf("Use valgrind to find all the leaks!\n\n");

    leak_type1();
    leak_type2();
    leak_type3();
    leak_type4();

    printf("\nProgram finished. Now run:\n");
    printf("valgrind --leak-check=full ./leaky_program\n");

    return 0;
}
