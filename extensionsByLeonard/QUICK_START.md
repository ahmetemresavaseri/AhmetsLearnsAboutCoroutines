# Quick Start Guide

## First Steps

### 1. Pick Your First Task
**Recommended starter:** `Datastructures/01_DynamicArray`

```bash
cd cLearn/Datastructures/01_DynamicArray
cat description.txt
```

### 2. Understand the Task
- Read `description.txt` for requirements
- Look at the `.h` file for function signatures
- Check `test_*.c` to see what's being tested

### 3. Implement
Edit the `.c` file and fill in the `TODO` sections:
```c
// Before:
DynamicArray* create_array(size_t initial_capacity) {
    // Your implementation here
    return NULL;
}

// After:
DynamicArray* create_array(size_t initial_capacity) {
    DynamicArray* arr = malloc(sizeof(DynamicArray));
    arr->data = malloc(initial_capacity * sizeof(int));
    arr->size = 0;
    arr->capacity = initial_capacity;
    return arr;
}
```

### 4. Compile
```bash
gcc -Wall -Wextra -g -o test test_file.c implementation.c
```

### 5. Test
```bash
./test
```

### 6. Debug (if needed)
```bash
# For memory errors:
valgrind --leak-check=full ./test

# For crashes:
gdb ./test
```

## Task Difficulty Guide

### ⭐ Easy (Start Here)
- Datastructures/01_DynamicArray
- Datastructures/03_Stack
- CompilationLinking/01_MultiFile
- ProblemSolving/01_ArrayProblems

### ⭐⭐ Medium
- Datastructures/02_LinkedList
- Datastructures/04_Queue
- MemoryManagement/01_MemoryLeaks
- MemoryManagement/02_CachePerformance
- ProblemSolving/02_StringProblems
- ProblemSolving/03_Recursion

### ⭐⭐⭐ Hard
- Datastructures/05_BinaryTree
- Datastructures/06_HashTable
- MemoryManagement/04_CustomAllocator
- MemoryManagement/05_MemoryPool
- ProblemSolving/04_BitManipulation
- ProblemSolving/05_AdvancedChallenges

## Common Compilation Commands

### Basic Compilation
```bash
gcc program.c -o program
```

### With Warnings (Recommended)
```bash
gcc -Wall -Wextra program.c -o program
```

### Debug Build
```bash
gcc -Wall -Wextra -g -O0 program.c -o program
```

### Optimized Build
```bash
gcc -Wall -Wextra -O3 program.c -o program
```

### Multi-File Compilation
```bash
gcc -Wall -Wextra main.c utils.c -o program
```

### With Include Directories
```bash
gcc -Wall -Wextra -Iinclude main.c -o program
```

### Linking Libraries
```bash
# Static library
gcc main.c -L. -lmylib -o program

# Dynamic library
gcc main.c -L. -lmylib -Wl,-rpath,. -o program
```

## Essential Debugging Commands

### Valgrind (Memory Errors)
```bash
# Basic check
valgrind ./program

# Detailed leak check
valgrind --leak-check=full --show-leak-kinds=all ./program

# Track uninitialized values
valgrind --track-origins=yes ./program
```

### GDB (Debugger)
```bash
# Start debugging
gdb ./program

# Common GDB commands:
(gdb) run                 # Start program
(gdb) break main          # Set breakpoint at main
(gdb) break file.c:42     # Set breakpoint at line
(gdb) next                # Step over
(gdb) step                # Step into
(gdb) continue            # Continue execution
(gdb) print variable      # Print variable value
(gdb) backtrace           # Show call stack
(gdb) quit                # Exit GDB
```

### Compiler Sanitizers
```bash
# Address Sanitizer (memory errors)
gcc -fsanitize=address -g program.c -o program

# Undefined Behavior Sanitizer
gcc -fsanitize=undefined -g program.c -o program

# Both
gcc -fsanitize=address,undefined -g program.c -o program
```

## Tips for Each Topic

### Data Structures
- Draw the structure on paper first
- Test edge cases (empty, one element, full)
- Use valgrind to check for memory leaks
- Think about time complexity

### Memory Management
- Always pair malloc with free
- Check return values of malloc
- Use valgrind religiously
- Watch for off-by-one errors

### Compilation & Linking
- Understand each compilation flag
- Use `nm` to inspect symbols in libraries
- Use `ldd` to check dynamic dependencies
- Read compiler error messages carefully

### Problem Solving
- Start with brute force, then optimize
- Write out examples on paper
- Consider edge cases
- Test with small inputs first

## Quick Troubleshooting

### Compilation Errors
```
undefined reference to `function`
→ Forgot to link the file containing the function
→ Solution: Add the .c file to gcc command
```

```
implicit declaration of function
→ Missing #include or function prototype
→ Solution: Add proper header file
```

### Runtime Errors
```
Segmentation fault
→ Accessing invalid memory (NULL pointer, out of bounds)
→ Solution: Use gdb or valgrind to find the line
```

```
Memory leak detected
→ malloc without free
→ Solution: Use valgrind to find leak location
```

### Logic Errors
```
Tests failing
→ Implementation doesn't match requirements
→ Solution: Re-read description, add printf debugging
```

## Next Steps

1. **Complete your first task** - Pick an easy one!
2. **Read the main README.md** - For comprehensive guide
3. **Join C communities** - Ask questions, share solutions
4. **Build a project** - Combine multiple concepts
5. **Keep learning** - C is a journey, not a destination

---

**Remember:** It's okay to struggle! That's how you learn.
Don't hesitate to look up concepts, but try to solve problems yourself first.

Happy coding! 🎯
