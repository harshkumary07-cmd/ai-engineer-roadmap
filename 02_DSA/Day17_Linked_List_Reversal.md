# Day 17 — Reversing a Singly Linked List

## 1. Recall gate

Before practicing reversal, independently create a list with three nodes, insert at index 1, remove index 0, then free the list. Explain why changing a head through Node*& affects the caller.

A pointer stores an address; copying a pointer does not copy its node. A reference aliases an existing object. nullptr represents no node. Dereferencing nullptr or using a deleted node is undefined behavior.

If these operations fail, revisit Day 15–16 before attempting cycles or palindrome.

## 2. The problem

Reverse the direction of every link.

```text
Before: head -> 10 -> 20 -> 30 -> nullptr
After:  head -> 30 -> 20 -> 10 -> nullptr
```

A value-swapping or array-based solution may reverse the displayed values but does not reverse the actual links. Our target is O(n) time and O(1) auxiliary space.

## 3. Build the logic

Maintain three pointers:

- prev: head of the already reversed prefix.
- cur: first node in the unprocessed suffix.
- next: temporarily saves the successor of cur.

At each iteration, save the successor, reverse the current arrow, advance prev, then advance cur.

```cpp
Node* reverseList(Node* head) {
    Node* prev = nullptr;
    Node* cur = head;
    while (cur != nullptr) {
        Node* next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    return prev;
}
```

Call with head = reverseList(head); because the last node becomes the new head.

## 4. Dry run

Input: 10 -> 20 -> 30 -> nullptr

| Iteration | Saved next | Reversed prefix (prev) | Unprocessed (cur) |
|---|---|---|---|
| Initial | — | nullptr | 10 -> 20 -> 30 |
| 1 | 20 | 10 -> nullptr | 20 -> 30 |
| 2 | 30 | 20 -> 10 -> nullptr | 30 |
| 3 | nullptr | 30 -> 20 -> 10 -> nullptr | nullptr |

Loop invariant: before each iteration, prev points to the reversed prefix and cur points to the untouched suffix. Together they contain exactly the original nodes. When cur is null, the prefix contains the entire list.

## 5. Why save next first?

If cur->next is changed before retaining its old value, the address of the original successor may be lost. That can lose access to the remaining list, create leaks, and produce an incorrect reversal.

```text
Correct order
save successor -> change arrow -> move prev -> move cur
```

Reversal preserves ownership of all nodes; no new or delete is required. Release the acyclic list once at the end.

## 6. Edge cases

| Input | Output |
|---|---|
| Empty list | Empty list |
| 5 | 5 |
| 1 -> 2 | 2 -> 1 |
| 1 -> 1 -> 2 | 2 -> 1 -> 1 |

Duplicate values do not change the pointer algorithm.

## 7. Complexity

The loop visits each of n nodes exactly once. Time O(n). Only a fixed number of pointer variables are used: auxiliary space O(1). Recursive reversal also takes O(n) time but uses O(n) call stack space; iterative reversal is today's primary approach.

## 8. Practical implementation

1. Code the iterative function independently.
2. Test empty, one-node, two-node and repeated-value cases.
3. Reverse twice and verify the original order.
4. Explain why returning prev, not cur, is correct.
5. Implement with Node*& as an alternative, updating the caller's head.
6. Only then inspect program 150.

Compile the combined practice runner from the repository root:

```cmd
g++ -std=c++17 -Wall -Wextra -pedantic 02_DSA/day17_practice.cpp -o day17.exe
day17.exe
```

Sample input (ID first): 150, then 4, then 10 20 30 40, separated by whitespace. Expected output: 40 30 20 10.

## 9. Handwritten notes

Draw all arrows for a three-node reversal. Record the four pointer updates in order, the loop invariant, the final return value, and the two complexity statements. Revise from a blank page after 1, 3 and 7 days.
