# Day 16 — Singly Linked Lists: Insertion and Deletion

> Learning objective: manipulate links independently, not memorize complete programs.

## 1. Foundation gate (before moving forward)

- Explain the difference between an address, a pointer and a reference.
- Draw three nodes, including the final nullptr. Write a traversal from memory.
- Predict the difference between passing Node* by value and Node*& by reference.
- Construct and release a two-node list without leaking either node.
- Write array frequency counting using a loop. If this fails, finish the hashing revision before advancing.

## 2. Node representation

A singly linked list is a sequence of nodes; each contains data and the address of the next node. Nodes need not be contiguous.

```cpp
struct Node {
    int data;
    Node* next;
    explicit Node(int value) : data(value), next(nullptr) {}
};
```

```text
 head
   |
   v
[10 | next] ---> [20 | next] ---> [30 | nullptr]
```

- head is the pointer to the first node; nullptr means no node.
- cur->data is equivalent to (*cur).data when cur is valid.
- Node* cur = head copies the pointer, not the node.
- Node*& head aliases the caller's head pointer, so changing head updates the caller's list.
- new Node(value) allocates a node; delete node ends its lifetime. Never dereference or delete it again.

### Ownership

For today's exercises only, the program owns every node reachable from head. Allocate once per insertion, release once per removal, and call clear at the end. No shared nodes or cycles are allowed. In production C++, prefer RAII and standard containers when applicable; raw pointers here teach DSA mechanics.

## 3. Insert at a position (zero-based)

For n nodes, insertion positions are 0 through n. Inserting at 0 changes head. For p > 0, locate the node at p - 1.

```text
Before: 10 -> 20 -> 30
Insert 15 at position 1:
1. prev = node 10
2. node = new Node(15)
3. node->next = prev->next   (15 -> 20)
4. prev->next = node         (10 -> 15)
After: 10 -> 15 -> 20 -> 30
```

The order matters: reconnecting prev first could lose access to the old suffix.

### Head insertion

```cpp
Node* node = new Node(value);
node->next = head;
head = node;
```

### Middle or tail insertion

```cpp
// prev must refer to an existing node.
Node* node = new Node(value);
node->next = prev->next;
prev->next = node;
```

| Case | Position | Result |
|---|---|---|
| Empty list | 0 | New node becomes head |
| Three nodes | 3 | Append after node at index 2 |
| Three nodes | 4 | Invalid, no mutation |
| Any list | -1 | Invalid |

Time: O(1) at head or with predecessor already known; O(n) worst case when locating a position. Auxiliary space O(1), plus the new node.

## 4. Delete at a position

Valid deletion positions are 0 through n - 1.

```text
Before: 10 -> 20 -> 30 -> 40
Delete index 2:
victim = node 30
prev = node 20
prev->next = victim->next   (20 -> 40)
delete victim
After: 10 -> 20 -> 40
```

### Head deletion

```cpp
if (head != nullptr) {
    Node* victim = head;
    head = head->next;
    delete victim;
}
```

### Middle deletion

```cpp
// prev and prev->next must be valid.
Node* victim = prev->next;
prev->next = victim->next;
delete victim;
```

Deletion at the tail is not constant time in a singly linked list with only head; locate the predecessor. For a one-node list, deleting the last node updates head to nullptr.

## 5. Remove matching values: building logic

For first occurrence, stop after the first removal. For all occurrences, repeat removal at head and then inspect cur->next.

| Step | current list | action |
|---|---|---|
| 1 | 4 -> 4 -> 7 -> 4 -> 9 -> 4 | Remove head 4 |
| 2 | 4 -> 7 -> 4 -> 9 -> 4 | Remove head 4 |
| 3 | 7 -> 4 -> 9 -> 4 | At 7, remove next 4 |
| 4 | 7 -> 9 -> 4 | Advance cur to 9 |
| 5 | 7 -> 9 | At 9, remove next 4 |

After deleting the successor, don't advance cur immediately: consecutive matches might remain.

## 6. Common bugs

| Bug | Consequence | Fix |
|---|---|---|
| Reading cur->next when cur is nullptr | Undefined behavior | Validate pointer first |
| delete victim before reading victim->next | Use after free | Reconnect before delete |
| Removing head without updating caller | Dangling head | Pass Node*& or return new head |
| Replacing a link without preserving old successor | Lost nodes | Save/reconnect successor first |
| Deleting a node twice | Undefined behavior | Single owner; remove once |
| Skipping adjacent targets | Incorrect result | Stay at predecessor after deletion |

## 7. Practice and interview questions

1. Insert at head, middle, tail and invalid position. Dry-run every case.
2. Delete head, middle, tail and invalid position.
3. Delete a value that occurs consecutively. Try all nodes matching and zero matches.
4. Explain to an interviewer why a linked list does not offer O(1) indexed access.
5. Compare array and linked list insertion: array shifting vs locating and rewiring nodes.

Use programs 144–148 after independent attempts. Submit your own code and dry run, not only the reference.

## 8. Quick handwritten revision

Draw before/after arrows for insertion and deletion; mark the node being released. Write the valid index ranges, head edge case, and O(n)/O(1) distinction. Recall tomorrow, after three days and after seven days.
