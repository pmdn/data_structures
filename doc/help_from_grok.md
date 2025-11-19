Implementing fundamental data structures in C for an educational project is a great way to understand their mechanics. Starting with static
arrays is a solid choice since they’re simple, foundational, and help you grasp memory management before moving to dynamic structures.
Below, I’ll outline a structured approach to designing and implementing static arrays in C, including function definitions, and provide a
roadmap for progressing to other data structures. I’ll keep it concise yet comprehensive, focusing on clarity for learning purposes.

### Approach to Implementing Static Arrays

**Why Start with Static Arrays?**
- Static arrays have a fixed size, making them straightforward to implement and understand.
- They introduce key concepts like indexing, memory allocation, and bounds checking.
- They’re a building block for more complex structures (e.g., dynamic arrays, stacks, queues).

**Steps to Implement Static Arrays**
1. **Define the Data Structure**: Create a structure to represent the static array, including the array itself and metadata (e.g., size, capacity).
2. **Identify Core Operations**: Define functions for common operations like initialization, insertion, deletion, searching, and traversal.
3. **Handle Edge Cases**: Ensure functions check for array bounds, empty/full states, and invalid inputs.
4. **Test Thoroughly**: Write test cases to verify functionality and edge cases.
5. **Plan Progression**: Use lessons from static arrays to implement dynamic arrays, then move to linked lists, stacks, queues, etc.

### Static Array Implementation in C

Below is a complete C implementation of a static array with function definitions and explanations. I’ll assume the array stores integers for
simplicity, but you can generalize it to other types using `void*` or macros later.

#### 1. Define the Static Array Structure
```c
#define MAX_SIZE 100 // Maximum capacity of the static array

typedef struct {
    int data[MAX_SIZE]; // Fixed-size array
    int size;           // Current number of elements
    int capacity;       // Maximum number of elements (fixed)
} StaticArray;
```

- `data`: Stores the elements.
- `size`: Tracks the number of elements currently in the array.
- `capacity`: Fixed at `MAX_SIZE`, the maximum number of elements the array can hold.

#### 2. Core Functions to Implement
Here are the essential functions to design, with their purpose and considerations:

- **Initialize the Array**
  ```c
  void initArray(StaticArray *arr) {
      arr->size = 0;
      arr->capacity = MAX_SIZE;
  }
  ```
  - **Purpose**: Sets up an empty array.
  - **Edge Cases**: None, as it just resets metadata.

- **Insert Element at End**
  ```c
  int insertEnd(StaticArray *arr, int value) {
      if (arr->size >= arr->capacity) {
          return -1; // Array is full
      }
      arr->data[arr->size] = value;
      arr->size++;
      return 0; // Success
  }
  ```
  - **Purpose**: Adds an element to the end of the array.
  - **Edge Cases**: Check if the array is full (`size >= capacity`).

- **Insert Element at Index**
  ```c
  int insertAt(StaticArray *arr, int value, int index) {
      if (index < 0 || index > arr->size || arr->size >= arr->capacity) {
          return -1; // Invalid index or array full
      }
      // Shift elements to the right
      for (int i = arr->size; i > index; i--) {
          arr->data[i] = arr->data[i - 1];
      }
      arr->data[index] = value;
      arr->size++;
      return 0; // Success
  }
  ```
  - **Purpose**: Inserts an element at a specific index, shifting subsequent elements.
  - **Edge Cases**: Check for invalid index (`index < 0` or `index > size`) and array full.

- **Delete Element at Index**
  ```c
  int deleteAt(StaticArray *arr, int index) {
      if (index < 0 || index >= arr->size) {
          return -1; // Invalid index
      }
      // Shift elements to the left
      for (int i = index; i < arr->size - 1; i++) {
          arr->data[i] = arr->data[i + 1];
      }
      arr->size--;
      return 0; // Success
  }
  ```
  - **Purpose**: Removes an element at a specific index, shifting subsequent elements.
  - **Edge Cases**: Check for invalid index.

- **Search for an Element**
  ```c
  int search(StaticArray *arr, int value) {
      for (int i = 0; i < arr->size; i++) {
          if (arr->data[i] == value) {
              return i; // Return index of first occurrence
          }
      }
      return -1; // Not found
  }
  ```
  - **Purpose**: Finds the index of the first occurrence of a value.
  - **Edge Cases**: Handle empty array (implicitly handled since `size` is 0).

- **Print Array**
  ```c
  void printArray(StaticArray *arr) {
      printf("[");
      for (int i = 0; i < arr->size; i++) {
          printf("%d", arr->data[i]);
          if (i < arr->size - 1) printf(", ");
      }
      printf("]\n");
  }
  ```
  - **Purpose**: Displays the array’s contents for debugging/testing.
  - **Edge Cases**: Handle empty array (prints `[]`).

#### 3. Example Usage
Here’s a sample `main` function to test the implementation:
```c
#include <stdio.h>

int main() {
    StaticArray arr;
    initArray(&arr);

    // Test insertions
    insertEnd(&arr, 10); // [10]
    insertEnd(&arr, 20); // [10, 20]
    insertAt(&arr, 15, 1); // [10, 15, 20]
    printArray(&arr);

    // Test search
    printf("Index of 15: %d\n", search(&arr, 15)); // Should print 1

    // Test deletion
    deleteAt(&arr, 1); // [10, 20]
    printArray(&arr);

    return 0;
}
```

#### 4. Error Handling and Return Codes
- Use return codes (`0` for success, `-1` for failure) to indicate operation status.
- Check for edge cases like:
  - Array full (`size >= capacity`).
  - Invalid indices (`index < 0` or `index >= size` for deletion, `index > size` for insertion).
  - Empty array (implicitly handled in most operations via `size`).

#### 5. Testing Strategy
- Test normal cases: Insert elements, delete elements, search for existing values.
- Test edge cases: Insert into full array, delete from empty array, invalid indices.
- Test boundary cases: Insert/delete at index 0 or `size - 1`.

### Progression to Other Data Structures
Once you’re comfortable with static arrays, extend your project to other fundamental data structures. Here’s a suggested order and key
functions to implement:

1. **Dynamic Array (Vector-like)**
   - Use `malloc`/`realloc` to resize the array dynamically.
   - Key Functions: `init`, `insertEnd`, `insertAt`, `deleteAt`, `resize`, `search`, `free`.
   - Learning Focus: Memory management, dynamic allocation.

2. **Singly Linked List**
   - Use a `Node` struct with data and a pointer to the next node.
   - Key Functions: `createNode`, `insertFront`, `insertEnd`, `insertAt`, `deleteAt`, `search`, `freeList`.
   - Learning Focus: Pointer manipulation, dynamic memory.

3. **Stack (Array or Linked List-based)**
   - Array-based: Use static/dynamic array with a top pointer.
   - Key Functions: `push`, `pop`, `peek`, `isEmpty`, `isFull` (array-based).
   - Learning Focus: LIFO behavior, restricted access.

4. **Queue (Array or Linked List-based)**
   - Array-based: Use circular buffer to optimize space.
p   - Key Functions: `enqueue`, `dequeue`, `front`, `isEmpty`, `isFull` (array-based).
   - Learning Focus: FIFO behavior, circular buffer logic.

5. **Binary Search Tree (BST)**
   - Use a `Node` struct with data, left, and right pointers.
   - Key Functions: `insert`, `delete`, `search`, `inorderTraversal`, `freeTree`.
   - Learning Focus: Recursion, tree traversals.

### Tips for Implementation
- **Modularity**: Keep each data structure in its own `.h` and `.c` files (e.g., `static_array.h`, `static_array.c`).
- **Consistency**: Use similar function signatures across data structures (e.g., `insert`, `delete`, `search`).
- **Error Handling**: Always validate inputs and return appropriate error codes.
- **Testing**: Write a separate test file for each data structure to verify functionality.
- **Documentation**: Comment your code to explain logic, especially for edge cases.

### Next Steps
1. Implement the static array code above and test it thoroughly.
2. Modify the array to store different data types (e.g., use `void*` or a union).
3. Move to dynamic arrays by introducing `malloc` and `realloc`.
4. Progress to linked lists, stacks, queues, and trees, applying lessons learned.
