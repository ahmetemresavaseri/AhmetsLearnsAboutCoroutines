# C Programming Learning Path

A comprehensive, hands-on learning resource for mastering C programming through practical tasks and challenges.

## 📚 Overview

This learning path is designed to take you from C fundamentals to advanced topics through carefully structured programming tasks. Each topic includes:
- Detailed descriptions and learning objectives
- Starter code templates
- Comprehensive test suites
- Progressive difficulty levels

## 🎯 Topics Covered

### 1. Data Structures
Build fundamental data structures from scratch:
- **Dynamic Array** (Easy) - Memory management basics
- **Linked List** (Easy-Medium) - Pointer manipulation
- **Stack** (Easy) - LIFO operations
- **Queue** (Easy-Medium) - FIFO operations
- **Binary Search Tree** (Medium-Hard) - Tree structures and recursion
- **Hash Table** (Hard) - Hashing and collision resolution

### 2. Memory Management & Architecture
Understand how memory works at a low level:
- **Memory Leaks** (Easy-Medium) - Detecting and fixing with valgrind
- **Cache Performance** (Medium) - Cache-friendly code, AoS vs SoA
- **Memory Alignment** (Medium) - Struct padding and optimization
- **Custom Allocator** (Hard) - Building your own malloc/free
- **Memory Pool** (Medium-Hard) - Fast fixed-size allocation

### 3. Compilation & Linking
Master the build process:
- **Multi-File Projects** (Easy) - Header files and compilation
- **Static Libraries** (Medium) - Creating and linking .a files
- **Dynamic Libraries** (Medium-Hard) - Shared libraries and loading
- **Makefiles** (Medium) - Automating builds

### 4. Problem Solving
Sharpen your algorithmic skills:
- **Array Problems** (Easy-Medium) - Common array algorithms
- **String Problems** (Easy-Medium) - String manipulation
- **Recursion** (Medium) - Recursive thinking
- **Bit Manipulation** (Medium-Hard) - Bitwise operations
- **Advanced Challenges** (Hard) - Complex algorithms

## 🚀 Getting Started

### Prerequisites
- GCC compiler (or similar C compiler)
- Make (optional but recommended)
- Valgrind (for memory leak detection)
- Linux/Unix environment (or WSL on Windows)

### Setup
```bash
cd cLearn
# Navigate to any topic directory and start coding!
cd Datastructures/01_DynamicArray
```

### Workflow

1. **Read the description.txt** - Understand the task requirements
2. **Implement the functions** - Fill in the TODOs in .c files
3. **Compile and test** - Use provided compilation commands
4. **Debug and iterate** - Use valgrind, gdb, etc.
5. **Add custom tests** - Extend test files with your own cases

### Example: Dynamic Array

```bash
cd Datastructures/01_DynamicArray

# Read the description
cat description.txt

# Implement functions in dynamic_array.c
# Then compile:
gcc -Wall -Wextra -g -o test_dynamic_array test_dynamic_array.c dynamic_array.c

# Run tests:
./test_dynamic_array
```

## 📖 Learning Path Recommendations

### Beginner Path
1. Start with **Data Structures**: Dynamic Array → Linked List → Stack → Queue
2. Move to **Compilation & Linking**: Multi-File Projects → Static Libraries
3. Practice **Problem Solving**: Array Problems → String Problems

### Intermediate Path
1. Complete **Data Structures**: Binary Tree → Hash Table
2. Explore **Memory Management**: Memory Leaks → Cache Performance → Alignment
3. Tackle **Problem Solving**: Recursion → Bit Manipulation

### Advanced Path
1. Master **Memory Management**: Custom Allocator → Memory Pool
2. Complete **Compilation & Linking**: Dynamic Libraries → Makefiles
3. Challenge yourself: **Advanced Problems** → LRU Cache, Expression Evaluator, etc.

## 💡 Tips for Success

1. **Read descriptions carefully** - They contain important hints and requirements
2. **Compile with warnings** - Always use `-Wall -Wextra`
3. **Test incrementally** - Don't write everything at once
4. **Use debugging tools**:
   - `gdb` for debugging
   - `valgrind` for memory errors
   - `printf` debugging when needed
5. **Draw diagrams** - Visualize data structures and memory layouts
6. **Research when stuck** - But try to solve first!
7. **Write custom tests** - Add your own test cases
8. **Focus on understanding** - Don't just make tests pass

## 🔧 Compilation Tips

### Debug Build
```bash
gcc -Wall -Wextra -g -O0 -DDEBUG source.c -o program
```

### Release Build
```bash
gcc -Wall -Wextra -O3 -DNDEBUG source.c -o program
```

### Check Memory Leaks
```bash
valgrind --leak-check=full --show-leak-kinds=all ./program
```

### Generate Assembly
```bash
gcc -S -O2 source.c
```

## 📂 Directory Structure

```
cLearn/
├── Datastructures/
│   ├── 01_DynamicArray/
│   ├── 02_LinkedList/
│   ├── 03_Stack/
│   ├── 04_Queue/
│   ├── 05_BinaryTree/
│   └── 06_HashTable/
├── MemoryManagement/
│   ├── 01_MemoryLeaks/
│   ├── 02_CachePerformance/
│   ├── 03_Alignment/
│   ├── 04_CustomAllocator/
│   └── 05_MemoryPool/
├── CompilationLinking/
│   ├── 01_MultiFile/
│   ├── 02_StaticLibrary/
│   ├── 03_DynamicLibrary/
│   └── 04_Makefile/
└── ProblemSolving/
    ├── 01_ArrayProblems/
    ├── 02_StringProblems/
    ├── 03_Recursion/
    ├── 04_BitManipulation/
    └── 05_AdvancedChallenges/
```

## 🎓 Additional Resources

### Books
- "The C Programming Language" by K&R
- "C Programming: A Modern Approach" by K.N. King
- "Expert C Programming" by Peter van der Linden

### Online Resources
- [C Reference](https://en.cppreference.com/w/c)
- [GCC Documentation](https://gcc.gnu.org/onlinedocs/)
- [Valgrind User Manual](https://valgrind.org/docs/manual/manual.html)

### Tools
- GDB - GNU Debugger
- Valgrind - Memory debugger
- AddressSanitizer - Runtime memory error detector
- Compiler Explorer - See assembly output online

## ⚡ Quick Reference

### Common GCC Flags
- `-Wall` - Enable common warnings
- `-Wextra` - Enable extra warnings
- `-g` - Include debugging information
- `-O0` - No optimization (good for debugging)
- `-O2` - Moderate optimization
- `-O3` - Aggressive optimization
- `-std=c11` - Use C11 standard
- `-pedantic` - Strict ISO C compliance

### Common Valgrind Commands
```bash
# Memory leak detection
valgrind --leak-check=full ./program

# Track origins of uninitialized values
valgrind --track-origins=yes ./program

# Generate suppression file
valgrind --gen-suppressions=all ./program
```

## 🏆 Challenges & Extensions

After completing the tasks, try these extensions:
- Implement thread-safe versions of data structures
- Add comprehensive error handling
- Optimize for performance (measure with profiling tools)
- Port data structures to use generic types (void pointers)
- Implement additional data structures (AVL tree, B-tree, etc.)
- Create a real project using multiple concepts

## 📝 License

This educational resource is provided as-is for learning purposes.
Feel free to modify, extend, and share!

---

**Happy Coding!** 🚀

Start your C mastery journey by picking a topic that interests you.
Remember: The best way to learn is by doing!
