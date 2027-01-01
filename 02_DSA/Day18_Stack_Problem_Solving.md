# Day 18 — Stack Problem Solving

## 1. Pattern recognition

When the most recent unmatched item must be resolved first, consider a stack. Do not treat every array or string problem as stack-based.

## 2. Reverse a string

Input: abc. Push a, b, c. Pop c, b, a. Answer: cba.

```text
bottom -> a | b | c <- top
pop order: c b a
```

Time O(n), auxiliary space O(n). In an ordinary mutable string, two pointers or std::reverse are O(1) auxiliary space; stack reversal is an exercise demonstrating LIFO, not the optimal choice for every reversal. The supplied line exercise is ASCII byte-based, not Unicode grapheme-aware.

## 3. Balanced brackets

Accept only six bracket characters. A string is valid when every closer matches the latest unmatched opener and no openers remain. Empty string is valid.

Algorithm:
1. Opening bracket: push it.
2. Closing bracket: if stack empty, reject.
3. Otherwise compare it to top; mismatch means reject.
4. Pop the matched opener.
5. After scanning, accept only if empty.

```text
character -> opener? -> yes: push
                 |
                 no
                 v
       stack empty or mismatch?
          yes -> reject
          no  -> pop
end -> stack empty? accept : reject
```

Dry run: {[()]}

| Character | Stack bottom-to-top | Decision |
|---|---|---|
| { | { | Push |
| [ | { [ | Push |
| ( | { [ ( | Push |
| ) | { [ | Match/pop |
| ] | { | Match/pop |
| } | empty | Match/pop |

Invalid examples: ([)] (wrong nesting), ] (no opener), (( (unmatched openers). Counting opening and closing symbols alone is insufficient; ([)] has equal counts but is wrong.

Invariant: the stack contains the unmatched opening brackets of the processed prefix in order. A closer must match the most recent one. Time O(n), space O(n) worst case.

## 4. Minimum stack (extension)

Requirement: push, pop, top and getMin all O(1). Recomputing minimum by scanning on every query costs O(n).

Store (value, minimum so far) at every depth:

| Operation | Stack pairs bottom-to-top | Minimum |
|---|---|---|
| push(5) | (5,5) | 5 |
| push(2) | (5,5),(2,2) | 2 |
| push(2) | (5,5),(2,2),(2,2) | 2 |
| pop() | (5,5),(2,2) | 2 |
| pop() | (5,5) | 5 |

Duplicated minima are preserved. When top is removed, the previous pair already stores the correct minimum. O(1) operations and O(n) storage. A second stack tracking minima is another valid approach if ties are handled.

## 5. Common mistakes

- Accessing top before empty check.
- Assuming pop returns the removed value.
- Failing to validate bracket type or unmatched leftover openers.
- Using only counts to validate different bracket types.
- Forgetting duplicate minimum values.
- Confusing a top index of -1 with a valid array index.

## 6. Independent practice

1. Implement program 159 after drawing an example.
2. Write balanced-parentheses validation from memory, first only () then all bracket types.
3. Explain correctness for ([)] and an empty string.
4. Only after core stack exercises pass, implement program 161.

Daily LeetCode: the existing scheduled pair takes priority. If no pair was assigned and stack fundamentals are understood, use 20 (Valid Parentheses) and 1047 (Remove All Adjacent Duplicates In String). For 1047, stack stores the processed string with adjacent duplicate pairs removed; examine the previous top before adding a character. Do not solve additional problems solely for streak quantity.

## 7. Handwritten revision

Write LIFO definition, five operations, under/overflow, the bracket invariant and the min-stack pair invariant. Re-attempt a failed problem at D+1, D+3 and D+7 without reading its solution.
