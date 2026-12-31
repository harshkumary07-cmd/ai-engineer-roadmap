# Day 17 — Two Pointers on Linked Lists

## 1. Pattern selection

Linked lists have sequential rather than random access. The useful patterns are:

| Requirement | Technique |
|---|---|
| Middle in one traversal | Slow/fast pointers |
| kth node from the end | Fixed gap |
| Detect a loop | Floyd's cycle detection |
| Find cycle entry | Floyd's second phase |
| Palindrome in constant auxiliary space | Split, reverse second half, compare, restore |

These are patterns, not interchangeable templates. Start with the input contract.

## 2. Middle of a list

Slow moves by one link each iteration; fast moves by two.

```cpp
Node* slow = head;
Node* fast = head;
while (fast != nullptr && fast->next != nullptr) {
    slow = slow->next;
    fast = fast->next->next;
}
```

| Step | Slow (value) | Fast (value) |
|---|---|---|
| Start | 10 | 10 |
| 1 | 20 | 30 |
| 2 | 30 | nullptr |

Input 10 -> 20 -> 30 -> 40: result is 30, the second middle. An odd five-node list ends with slow at the third node. Empty lists return nullptr. The condition uses short-circuit evaluation to avoid dereferencing a null fast pointer.

For a first-middle convention, handle empty input, then check fast->next and fast->next->next instead. Read the problem carefully.

## 3. kth from the end

k is one-based. Advance lead k links; if the list runs out too early reject k. Keep follow at head. Move lead and follow together until lead is null.

```text
List: 10 -> 20 -> 30 -> 40 -> 50 -> null
k = 2
After gap: follow=10, lead=30
Moves:     (20,40), (30,50), (40,null)
Answer:    40
```

The gap is maintained through the loop. k=1 returns the tail, k=n returns head. Invalid k includes zero, negative values, and k>n. Time O(n), auxiliary space O(1).

## 4. Floyd's cycle detection (extension)

A cycle exists when following next eventually revisits a node. A duplicate value alone is not a cycle.

```text
head -> A -> B -> C -> D
             ^         |
             |_________|
```

Slow and fast begin at head. Compare pointer identity after moving, not before moving and not by comparing node data. If fast reaches null or fast->next is null, the list is acyclic. Inside a cycle, fast gains one position on slow each iteration, so eventually they meet.

| Iteration | Slow | Fast |
|---|---|---|
| 0 | A | A |
| 1 | B | C |
| 2 | C | B |
| 3 | D | D |

Cycle detection takes O(n) time (n distinct reachable nodes) and O(1) auxiliary space. An unordered_set of visited addresses is an alternative taking O(n) auxiliary space and expected O(n) time.

### Find the entry

Let a be the number of links from head to the entry, b the distance from entry to the meeting point along the cycle, and c the cycle length. At the meeting, fast has travelled twice as far as slow; the difference is a multiple of c, so a+b is divisible by c. Therefore moving a steps from the meeting point reaches the entry.

Reset one pointer to head and leave the other at the meeting point. Move both one step until they meet. That node is the entry.

### Memory safety

A normal clear loop assumes an acyclic list. Our practice program creates a cycle by linking the last node to a selected entry; it retains the original tail pointer and disconnects it before freeing memory. Never blindly traverse or delete a cyclic list.

## 5. Linked list palindrome (extension)

Example: 1 -> 2 -> 3 -> 2 -> 1.

1. Find end of first half (slow stops at 3).
2. Reverse the second half (2 -> 1 becomes 1 -> 2).
3. Compare the first two values with reversed second half.
4. Reverse the second half again and reconnect, even if unequal.

For even length, the first half ends at the first middle. Compare only as many nodes as the second half contains. This avoids comparing the odd-length center twice.

Time O(n), auxiliary space O(1), original links restored. A vector-based palindrome check uses O(n) auxiliary space and is a useful first solution.

## 6. Typical mistakes

- Checking fast->next before checking fast.
- Comparing values instead of addresses in cycle detection.
- Choosing second middle when the question requires first.
- Losing the rest of the list during reversal.
- Not restoring the second half after a failed palindrome comparison.
- Passing a cyclic list to a cleanup routine expecting no cycle.

## 7. Practice gates

Core: programs 150, 151 and 152. Explain each stopping condition and dry-run odd/even/null cases.

Extensions: 153, 154 and 155 only after core success. Use the existing daily LeetCode assignment; if no pair is assigned, suggested pair is 206 (Reverse Linked List) and 876 (Middle of the Linked List).

## 8. Rapid recall

Write two pointer movement rules, one gap invariant, the cycle identity check, and the palindrome restoration requirement from memory. Do not memorize complete code.
