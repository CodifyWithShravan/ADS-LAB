# Advanced Data Structures (ADS) Laboratory Programs

This repository contains comprehensive implementations of all Advanced Data Structures laboratory programs in C language. All programs are designed to be educational, interactive, and thoroughly commented.

## Repository Structure

```
ADS/
├── Week1/
│   ├── towers_of_hanoi.c           # 1a. Towers of Hanoi
│   └── parenthesis_checker.c       # 1b. Parenthesis Checker
├── Week2/
│   ├── infix_to_postfix.c          # 2a. Infix to Postfix conversion
│   └── postfix_evaluation.c        # 2b. Postfix evaluation
├── Week3/
│   ├── tree_traversals.c           # 3a. Tree traversals (In/Pre/Post order)
│   ├── zigzag_level_order.c        # 3b. Zigzag level order traversal
│   └── lowest_common_ancestor.c    # 3c. Lowest Common Ancestor (LCA)
├── Week4/
│   ├── heaps.c                     # 4a. Min Heap and Max Heap
│   └── kth_largest_smallest.c      # 4b. Kth largest and smallest elements
├── Week5/
│   └── binary_search_tree.c        # BST insertion, deletion, searching
├── Week6/
│   ├── avl_tree_insertion.c        # 6a. AVL Tree insertion
│   └── avl_tree_deletion.c         # 6b. AVL Tree deletion and rotations
├── Week8/
│   └── b_trees.c                   # B-Trees implementation
├── Week9/
│   └── graph_traversals.c          # BFS and DFS
├── Week10/
│   ├── mst_algorithms.c            # Prim's and Kruskal's algorithms
│   └── dijkstra_algorithm.c        # Dijkstra's shortest path
├── Week11/
│   └── hashing.c                   # Hashing with collision resolution
└── Week12/
    └── dictionaries.c              # Dictionary implementation
```

## How to Compile and Run

### General Instructions

1. **Compilation**: Use GCC compiler to compile any program
   ```bash
   gcc -o program_name program_name.c
   ```

2. **Execution**: Run the compiled program
   ```bash
   ./program_name
   ```

### Week-wise Instructions

#### Week 1
```bash
# Towers of Hanoi
cd Week1
gcc -o towers_of_hanoi towers_of_hanoi.c
./towers_of_hanoi

# Parenthesis Checker
gcc -o parenthesis_checker parenthesis_checker.c
./parenthesis_checker
```

#### Week 2
```bash
# Infix to Postfix
cd Week2
gcc -o infix_to_postfix infix_to_postfix.c
./infix_to_postfix

# Postfix Evaluation
gcc -o postfix_evaluation postfix_evaluation.c -lm
./postfix_evaluation
```
*Note: `-lm` flag is needed for math functions*

#### Week 3
```bash
# Tree Traversals
cd Week3
gcc -o tree_traversals tree_traversals.c
./tree_traversals

# Zigzag Level Order
gcc -o zigzag_level_order zigzag_level_order.c
./zigzag_level_order

# Lowest Common Ancestor
gcc -o lowest_common_ancestor lowest_common_ancestor.c
./lowest_common_ancestor
```

#### Week 4
```bash
# Heaps
cd Week4
gcc -o heaps heaps.c
./heaps

# Kth Largest/Smallest
gcc -o kth_largest_smallest kth_largest_smallest.c
./kth_largest_smallest
```

#### Week 5
```bash
# Binary Search Tree
cd Week5
gcc -o binary_search_tree binary_search_tree.c
./binary_search_tree
```

## Program Features

### Week 1 Programs
- **Towers of Hanoi**: Recursive solution with step-by-step moves
- **Parenthesis Checker**: Stack-based validation with multiple bracket types

### Week 2 Programs
- **Infix to Postfix**: Handles operator precedence and associativity
- **Postfix Evaluation**: Supports both single and multi-digit numbers

### Week 3 Programs
- **Tree Traversals**: Inorder, Preorder, Postorder with visualization
- **Zigzag Level Order**: Both recursive and iterative implementations
- **LCA**: Works for both general binary trees and BSTs

### Week 4 Programs
- **Heaps**: Complete Min/Max heap implementation with heap sort
- **Kth Elements**: Multiple algorithms (heap, sorting, quick select)

### Week 5 Programs
- **BST**: Complete BST operations with tree visualization

## Input/Output Examples

### Towers of Hanoi (3 disks)
```
Input: 3
Output:
Move disk 1 from A to C
Move disk 2 from A to B
Move disk 1 from C to B
Move disk 3 from A to C
Move disk 1 from B to A
Move disk 2 from B to C
Move disk 1 from A to C
Total moves: 7
```

### Parenthesis Checker
```
Input: "([{}])"
Output: The parentheses are BALANCED.

Input: "([)]"
Output: The parentheses are NOT BALANCED.
```

### BST Operations
```
Operations: Insert 50, 30, 70, 20, 40
Inorder: 20 30 40 50 70 (sorted order)
```

## Key Features

1. **Well-commented code**: Each function has clear explanations
2. **Interactive menus**: User-friendly interfaces for testing
3. **Multiple implementations**: Different approaches for comparison
4. **Error handling**: Proper validation and error messages
5. **Memory management**: Proper allocation and deallocation
6. **Test cases**: Built-in examples for testing

## Compilation Tips

1. **Include math library** when needed: `-lm`
2. **Enable warnings**: `-Wall -Wextra` for better code quality
3. **Debug builds**: `-g` for debugging with GDB
4. **Optimized builds**: `-O2` for performance

Example with all flags:
```bash
gcc -Wall -Wextra -g -O2 -o program program.c -lm
```

## Troubleshooting

1. **Compilation errors**: Check for missing semicolons, brackets
2. **Segmentation faults**: Usually due to accessing NULL pointers
3. **Stack overflow**: For recursive programs, ensure proper base cases
4. **Memory leaks**: Always free allocated memory

## Author

Created for ADS Lab course with focus on:
- Educational clarity
- Practical implementation
- Industry-standard practices
- Comprehensive coverage of data structures

## License

Free to use for educational purposes.