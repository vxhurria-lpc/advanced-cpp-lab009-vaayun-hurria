# Heap Analysis Laboratory

## Required data structure
Students must implement a priority queue as a max-heap using a dynamic array/vector. The heap must satisfy the max-heap property:

- every parent node is greater than or equal to its children;
- the root contains the maximum value;
- the left and right child indices follow the formulas:
  - left child index = 2 * i + 1
  - right child index = 2 * i + 2
  - parent index = (i - 1) / 2

## Required operations
Students must implement and analyze:

- `push(value)`
- `pop()`
- `top()`
- `contains(value)`
- `buildHeap(values)`
- `heapSort()`
- `heapifyUp(index)`
- `heapifyDown(index)`

## Analysis requirements
Students should discuss the complexity of the following operations:

- insertion into a heap;
- deletion of the maximum;
- building a heap from an array;
- searching for an item in an array-backed heap;
- heap sort;
- memory usage.

Students should provide Big-Oh analysis for:

- push
- pop
- top
- buildHeap
- heapSort
- contains

## Expected complexity summary
- push: O(log n)
- pop: O(log n)
- top: O(1)
- buildHeap: O(n)
- heapSort: O(n log n)
- contains: O(n) in a standard heap

Students should also compare a heap to:

- a binary search tree;
- a sorted array;
- a priority queue abstraction.

## Heap Analysis

Here, **n** is the number of values stored in the heap.

### The Heap Property and Indexing

My max-heap is a complete binary tree stored in a `std::vector`. Every parent holds a value at least as large as its children, so the biggest value always sits at index 0. Because the tree is complete (it fills each level from left to right), it can be stored in an array without pointers, and the node at index `i` finds its relatives with these formulas:

- left child = `2 * i + 1`
- right child = `2 * i + 2`
- parent = `(i - 1) / 2`

A complete tree with n nodes is only about log₂ n levels tall, which is why most heap operations are fast.

### Big-Oh Summary

| Operation | Time Complexity |
|---|---|
| `push` | O(log n) |
| `pop` | O(log n) |
| `top` | O(1) |
| `buildHeap` | O(n) |
| `heapSort` | O(n log n) |
| `contains` | O(n) |

### Discussion

- **Insertion (`push`):** The value is added at the end of the vector, and then `heapifyUp` swaps it with its parent until the parent is larger. At most one swap happens per level, so insertion takes O(log n).
- **Removing the max (`pop`):** The root is replaced with the last element, and then `heapifyDown` swaps that element with its larger child until it fits. This also takes O(log n). `top` just reads index 0, so it is O(1).
- **Building a heap (`buildHeap`):** Instead of pushing values one by one, which costs O(n log n), I call `heapifyDown` on each non-leaf node, from the bottom of the tree up to the root. Most nodes are near the bottom and can only move a level or two, so the total work adds up to O(n).
- **Searching (`contains`):** A heap only knows that parents are larger than their children. It doesn't say which subtree holds a given value, so the search has to check every element, which is O(n).
- **Heap sort:** It pops all n values at O(log n) each, for O(n log n) total in every case. My version fills the result from the back to get ascending order.
- **Memory:** The heap uses O(n) space in one vector, with no pointers per node. My `heapSort` uses an extra O(n) because it copies the heap so the original isn't destroyed. An in-place heap sort would use only O(1) extra space.

### Comparison

- **Heap vs. binary search tree:** A BST keeps all of its values in order, so searching is O(log n) when the tree is balanced. A heap can't search quickly, but it gives O(1) access to the maximum, builds in O(n), and is always balanced. A plain BST can degrade to O(n) on sorted input.
- **Heap vs. sorted array:** A sorted array finds the max in O(1) and searches in O(log n), but each insertion costs O(n) because elements must shift over. A heap keeps both insertion and removal at O(log n).
- **Heap vs. the priority queue abstraction:** A priority queue is the idea of a collection where you always remove the highest-priority item. A heap is the usual way to implement one, and C++'s `std::priority_queue` uses a heap internally.

### When a Heap Is the Better Choice

A heap fits best when a program keeps asking for the largest (or smallest) item while values are added and removed, as in task scheduling or Dijkstra's algorithm. When you need to search for arbitrary values or keep everything in sorted order, a BST or a sorted array is the better choice.