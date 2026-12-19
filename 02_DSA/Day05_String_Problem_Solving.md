# Day 05 — String Problem-Solving Patterns

**C++17 | Placement Academy**

Study Day05_Strings_Foundations.md first. The exercises use ASCII text. Define case sensitivity, whitespace handling and result format before coding.

## 1. Linear scan and counters

One traversal can calculate length, count vowels, count digits/spaces or track character frequencies.

Example: "A1 b!" contains 2 letters, 1 digit, 1 whitespace character, 1 other character.
Use mutually exclusive categories with an if/else-if chain. Time O(n), auxiliary O(1).

## 2. Reversal and palindrome

Two indices can start at opposite ends. Use half-open right boundary to safely handle an empty string.

```cpp
size_t left = 0;
size_t right = s.size();

while (left < right) {
    --right;
    if (left >= right) break;
    swap(s[left], s[right]);
    ++left;
}
```

Dry run for "abcd":

| Step | left / right compared | String |
| --- | --- | --- |
| Start | — | abcd |
| Swap | 0,3 | dbca |
| Swap | 1,2 | dcba |

O(n) time, O(1) auxiliary excluding input. Compare with building a new reversed string, which requires O(n) extra storage.

Exact palindrome: compare characters from opposite ends; any mismatch means false. Empty and one-character strings are palindromes.

Normalized palindrome: ignore non-alphanumeric ASCII characters, compare lowercase forms. "A man, a plan, a canal: Panama" is a palindrome under that definition. Do not confuse it with exact equality.

```mermaid
flowchart TD
    A[Start left and right] --> B[Skip irrelevant characters if normalization required]
    B --> C{Pointers crossed?}
    C -->|Yes| D[Palindrome]
    C -->|No| E{Characters equal?}
    E -->|No| F[Not palindrome]
    E -->|Yes| G[Move inward]
    G --> B
```

An ASCII classification check and a lowercase comparison take constant work per visited byte. Each index moves only inward, so O(n) time.

## 3. Word boundaries

A word here is a maximal non-whitespace token. Punctuation stays inside words. Multiple spaces, tabs, leading and trailing spaces must not create empty words.

Example: "  C++   is fun  " -> 3 words.

Maintain a boolean inWord or detect transitions from whitespace to non-whitespace.

| Character category | Previous state | Action |
| --- | --- | --- |
| Non-whitespace | Outside | Count one new word; enter |
| Non-whitespace | Inside | Continue word |
| Whitespace | Inside/outside | Exit word |

For the longest word, track start index and current token length; update best only for strictly longer, so the first tied token wins. Time O(n); returning/printing the longest word costs its length.

## 4. Remove whitespace and preserve order

Read each character. If not whitespace, append to a result string. Reserve capacity if appropriate. Time O(n) amortized; storage O(n) for the output. In-place compaction is also possible with a write index. It differs from trimming, which removes only leading/trailing whitespace.

## 5. Frequency and distinct values

A fixed 256-entry frequency table can count ASCII-compatible 8-bit unsigned char values. Always cast signed char to unsigned char before indexing. This is not full Unicode analysis.

First unique byte index:
1. Count occurrences.
2. Traverse original order.
3. Return first index with count 1, or -1.

For "swiss": s=3, w=1, i=1. First unique index=1 (w).

Remove repeated characters preserving first occurrences:
- Track seen[256].
- Scan original string; append only first occurrence.
- "banana" -> "ban".

Both require O(n) time and O(1) counting space for the fixed byte alphabet (plus required output for removal).

## 6. Longest common prefix

Given words ["flower","flow","flight"], return longest prefix shared by every word: "fl".

Compare columns using the first word as a reference. At each index, stop when another word is shorter or character mismatches.

```text
flower
flow
flight
^^
Common prefix
```

If there are k words and the shortest length is L, the upper bound is O(k(L+1)) character/bound checks; output at most L. Input collection storage is excluded. Empty list or any empty string yields an empty prefix. This pattern avoids sorting all words.

## 7. Reverse word order

Input: "  hello   world  "
Output: "world hello"

Different from reversing every character. Parse words using istringstream or a manual tokenizer. Store words, then write in reverse order separated by one space. O(n) time in input/output length and O(n) extra storage for tokens. An in-place variant can use normalization and multiple reversals; deferred until basic logic is strong.

## 8. Practical sequence

| Program | Task | Priority |
| --- | --- | --- |
| 78 | Count characters manually | Warm-up |
| 79 | Count letters/digits/whitespace/other | Core |
| 80 | Reverse manually | Core |
| 81 | Exact palindrome | Core review |
| 82 | Normalized palindrome | Core |
| 83 | Count words | Core |
| 84 | Longest word (first tie) | Extension |
| 85 | Remove whitespace | Extension |
| 86 | First unique byte index | Core hashing review |
| 87 | Remove duplicates preserving order | Extension |
| 88 | Longest common prefix | Extension |
| 89 | Reverse word order | Extension |

Start with 78–83 and 86 if prerequisite assessment passes. The rest are a practice bank, not a requirement to finish all at once. Use the scheduled pair of LeetCode questions separately. For every solution, state the exact assumptions, dry-run, time/auxiliary space, and test empty/one-character/duplicate/space-heavy inputs.
