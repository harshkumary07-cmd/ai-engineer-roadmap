# Day 18 — Stack: Fundamentals and Implementation

## 1. Definition

A stack is a linear abstract data type that follows LIFO (Last In, First Out): the most recently inserted element is removed first. Imagine a stack of plates. Push adds at the top; pop removes from the top.

```text
push(10), push(20), push(30)

 TOP -> 30  <-- removed first
        20
        10
       ----
 pop() -> 30, new top = 20
```

Unlike a queue, a stack does not remove the oldest element. The underlying storage can be an array, a linked list, or a standard library container.

## 2. Operations

| Operation | Meaning | Typical time |
|---|---|---|
| push(x) | Insert x at top | O(1) |
| pop() | Remove top | O(1) |
| top()/peek() | Inspect top without removal | O(1) |
| empty() | Check zero elements | O(1) |
| size() | Number of active elements | O(1) with maintained count |

Underflow: requesting top/pop when empty. Overflow: pushing into a fixed-capacity stack that is full. A dynamically allocated stack has no fixed logical capacity unless one is imposed, but allocation can still fail.

## 3. Array implementation

Store values in contiguous, preallocated storage. Let used be the number of elements, initially zero. The top index is used - 1 only when nonempty.

```cpp
// arr has capacity slots; used starts at zero.
if (used < capacity) {
    arr[used] = value;
    ++used;
}
if (used > 0) {
    cout << arr[used - 1];
    --used; // logical removal
}
```

Dry run for capacity 3:

| Operation | Active values (bottom -> top) | used | Result |
|---|---|---:|---|
| push(5) | 5 | 1 | OK |
| push(8) | 5,8 | 2 | OK |
| top() | 5,8 | 2 | 8 |
| pop() | 5 | 1 | 8 |
| push(2) | 5,2 | 2 | OK |
| push(3) | 5,2,3 | 3 | OK |
| push(9) | 5,2,3 | 3 | Full |

In program 156, a vector is sized once to capacity and used as array storage; no push_back/pop_back changes its size. Each operation is O(1) after initialization; storage is O(capacity). In a resizing dynamic array, append is amortized O(1), but an individual resize is O(n).

## 4. Linked-list implementation

Use the head as the stack top.

```text
Before push(30): head -> 20 -> 10 -> null
After push:      head -> 30 -> 20 -> 10 -> null
After pop:       head -> 20 -> 10 -> null
```

Push creates a node that points to the old head, then changes head. Pop saves the old head, changes head to its successor, and deletes the old node. Maintain a size counter. No traversal is required.

A destructor releases all remaining nodes. Avoid copying a raw-pointer-owning stack: shallow copies would share ownership and risk double deletion. The reference class disables copying. Production C++ often uses standard containers or smart pointers instead of manual ownership.

| Property | Array storage | Linked stack |
|---|---|---|
| Memory | Contiguous | Individually allocated nodes |
| Capacity | Fixed for this exercise | Dynamically allocated |
| Top access | Index | Head |
| Overhead | Unused reserved slots | One next pointer per node |
| Operations | O(1) | O(1), excluding allocation variability |

Both implementations use a user-supplied logical capacity in the comparison exercise. For a linked stack the limit is imposed by the command runner, not a fixed array.

## 5. STL stack

```cpp
#include <iostream>
#include <stack>
using namespace std;

int main() {
    stack<int> st;
    st.push(10);
    st.push(20);
    cout << st.top() << '\n';
    st.pop();
    cout << st.size() << '\n';
    cout << st.empty() << '\n';
}
```

Output: 20, 1, 0 on separate lines. pop returns void. Save or print top before popping if you need the removed value. Do not call top or pop on an empty stack. std::stack is a container adapter; default backing storage is deque.

## 6. Where stacks are useful

- Matching delimiters and nested expressions.
- Undo history and depth-first exploration.
- Reversing order.
- Function call stack: conceptual LIFO activation records.
- Monotonic stacks: next greater/smaller element (later practice).

## 7. Practical gate

Before learning algorithms, independently implement push, pop, top, empty and size using an array. Then explain the linked-list equivalent and verify which node must be deleted. Finally use STL stack to reproduce the same output.

Practice programs 156–158 with capacity zero, empty pop, full push, negative values, duplicates and interleaved commands. Explain time and space.

Compile combined runner from your repository root:

```cmd
g++ -std=c++17 -Wall -Wextra -pedantic 02_DSA/day18_practice.cpp -o day18.exe
day18.exe
```

Enter program ID on its own line, then input described in Day18_All_Programs.md.
