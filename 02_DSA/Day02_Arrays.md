# Day 02 — Arrays

An array stores elements of the same type in contiguous memory. Built-in arrays have fixed extent and zero-based indexing. For base address B and element size S, address of element i is B+i*S; direct access is O(1). Example: 4-byte int, base 1000, index 3 gives 1012 (illustrative).

```cpp
int a[5]={10,20,30,40,50};
int b[5]={10,20}; // remaining zero
int c[5]={}; // all zero
int d[]={1,2,3}; // deduced size
```
Local uninitialized arrays must be assigned before reading. Valid indices are 0 through n-1; out-of-bounds access is undefined behavior. Runtime-sized built-in arrays are not standard C++; use fixed capacity with validated logical size or vector. `sizeof(a)/sizeof(a[0])` works for an actual array, not a pointer parameter. Two-dimensional arrays are arrays of arrays; matrices deferred.

| Operation | Approach | Time |
|---|---|---|
| Access/update | Index | O(1) |
| Traversal | i=0 to n-1 | O(n) |
| Insert | Shift right from end, increment logical size | O(n) worst |
| Delete | Shift left from index, decrement logical size | O(n) worst |
| Linear search | Compare sequentially, return index or -1 | O(n) worst |
| Reverse | Swap left/right and move inward | O(n) |
| Binary search | Sorted input, halve search interval | O(log n), deferred |

Insertion needs spare capacity; deletion does not shrink physical storage. Reverse printing is not in-place reversal. Largest/smallest must initialize from first element, not zero; second largest distinct must handle duplicates and missing second value. Sorted check compares adjacent elements. Stable move-zeroes compacts nonzero elements then fills remaining slots with zero.

## Arrays and functions
`void modify(int a[], int n)` adjusts the parameter to a pointer passed by value; modifying pointed-to elements modifies original storage. It is not literally pass by reference. `const int a[]` prevents modification through that pointer. `int (&a)[5]` is an actual reference to an array. Pass logical size separately.

## Vector preview
`vector<int> a={1,2,3}; a.push_back(4);` requires `<vector>`. Vector manages dynamic storage, supports size() and can be passed by value or reference. Full STL chapter deferred.

## Viva
Why O(1) access? Why shift backward for insertion? Why is array bounds checking important? Why does sizeof fail to recover array length from a pointer? What is the difference between logical size and capacity?

Programs 36–41 guided; 42–50 assigned, reference solutions supplied in this package but independent attempts pending.
