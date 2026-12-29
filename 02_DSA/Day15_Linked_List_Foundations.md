# Day 15 — Singly Linked List Foundations (C++)

## 1. Foundation gate

Before linked lists, independently write an array traversal, digit count with a local copy, and an array sum function. Explain what a pointer stores, dereferencing, nullptr, pass by value and reference. If these fail, use today's DSA block to remediate. Linked lists are not a substitute for mastering arrays and loops.

## 2. Definition

A linked list is a linear data structure consisting of nodes connected by links. A singly linked list node contains data and a pointer to the next node. The final node has next = nullptr. The head points to the first node; an empty list has head = nullptr.

```text
head
 |
 v
[10 | next] --> [20 | next] --> [30 | nullptr]
```

Nodes need not be contiguous in memory. Unlike a vector, a linked list does not support constant-time indexing.

| Operation | Vector | Singly linked list (head only) |
|---|---|---|
| Read by index | O(1) | O(n) worst case |
| Search unsorted data | O(n) | O(n) |
| Insert at front | O(n) shifts | O(1) |
| Append | Amortized O(1) | O(n), or O(1) with a tail pointer |
| Delete front | O(n) shifts | O(1) |

This assumes ordinary implementations, and excludes allocation overhead, printing and input construction.

## 3. Pointer refresh

```cpp
int value = 10;
int* p = &value;
cout << *p;   // reads 10
*p = 20;      // changes value
```

- &value obtains an address.
- int* declares a pointer to int.
- *p dereferences a valid pointer.
- nullptr represents no object; never dereference it.
- A reference to a pointer (Node*&) lets a function replace the caller's pointer.

## 4. Node structure

```cpp
struct Node {
    int data;
    Node* next;
    explicit Node(int value) : data(value), next(nullptr) {}
};
```

struct defines a user-defined type; members are public by default. The constructor initializes values. Node* next stores a node address, not an embedded next Node. Use p->data instead of (*p).data.

```cpp
Node* head = new Node(10);
head->next = new Node(20);
```

new allocates memory and constructs an object. delete destroys that object and releases memory. The caller owns every node in this educational list; release each exactly once. Modern production C++ often uses RAII containers and smart pointers instead of manual ownership; raw pointers here teach the underlying mechanics.

## 5. Traversal and search

```cpp
const Node* current = head;
while (current != nullptr) {
    cout << current->data << ' ';
    current = current->next;
}
```

current is an independent pointer variable holding the same initial address as head. Advancing current leaves head unchanged. Using const Node* prevents mutation through current. This traversal finishes at nullptr if the list is acyclic.

Dry run [10,20,30], target 20:

| current data | index | action |
|---:|---:|---|
| 10 | 0 | advance |
| 20 | 1 | match |

For absent target, return -1 after reaching nullptr. Time O(n), extra O(1).

## 6. Insert at head

```text
Before: head --> [20] --> [30] --> null
New:             [10]
Step 1: new.next = head
Step 2: head = new
After:  head --> [10] --> [20] --> [30] --> null
```

```cpp
void pushFront(Node*& head, int value) {
    Node* node = new Node(value);
    node->next = head;
    head = node;
}
```

Argument Node*& permits changing the caller's head. If head were passed by value, assigning it inside the function would only update a local copy. Mutating the pointed-to node through a copied pointer is a different operation and can still affect the original object.

## 7. Insert at tail

If list empty, head becomes the new node. Otherwise follow next until the last node, then set its next to the new node. Traversing takes O(n). Building a list with a maintained tail avoids repeated traversal and takes O(n) total instead of O(n^2).

## 8. Delete front and cleanup

```cpp
if (head != nullptr) {
    Node* old = head;
    head = head->next;
    delete old;
}
```

Keep a pointer to the old node, advance head before deleting it, then never use old again. Deleting a node does not automatically delete the nodes addressed by its raw next pointer. To clean up all nodes, repeat until head is nullptr.

```mermaid
flowchart TD
    A[Check head] --> B{nullptr?}
    B -- Yes --> C[Nothing to delete]
    B -- No --> D[Save old head]
    D --> E[Advance head]
    E --> F[Delete old node]
```

## 9. Common bugs

- Dereferencing nullptr on an empty list.
- Assigning head to new node before linking old head.
- Forgetting to advance current.
- Moving head during read-only traversal.
- Leaking a node by losing its address.
- Reading freed memory after delete.
- Deleting the same node twice.
- Confusing value equality with node identity.

## 10. Independent practice

Core programs 138–141; extensions 142–143 once pointers are secure. Test empty, one-node, duplicate and negative values; search absent target; insert into an empty list; delete from an empty list.

Exactly two daily LeetCode problems; use the existing scheduled pair. If unavailable and prerequisite gate passes, use #1290 (convert a binary number in a linked list to integer, only after understanding traversal) and #203 (remove linked list elements, extension after deletion concepts). If gate fails, reattempt two earlier array/string problems instead.

**Memory rule:** check pointer → preserve links → update head/tail → release removed node → verify traversal.
