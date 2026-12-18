# Day 03 — Python Strings and Built-in Collections

**AI Engineer Journey | Harsh Kumar | Python 3**

## 1. Why collections matter

AI/ML work uses sequences of records, feature values, labels, dictionaries and unique categories. Learn native Python structures before NumPy and Pandas. Do not substitute Python lists for numerical arrays when later learning vectorized numerical computation.

| Type | Ordered? | Mutable? | Duplicate values? | Syntax |
| --- | --- | --- | --- | --- |
| str | Yes | No | Yes | "hello" |
| list | Yes | Yes | Yes | [1,2] |
| tuple | Yes | No (tuple slots) | Yes | (1,2) |
| set | No guaranteed iteration order | Yes | No | {1,2} |
| dict | Insertion order | Yes | Values may repeat; keys unique | {"name": "Harsh"} |

Dictionary keys and set elements must be hashable. Immutable tuples may contain mutable objects; the tuple does not recursively freeze those objects.

## 2. Strings

A string is an immutable sequence of Unicode text characters.

```python
text = "Python"
print(text[0])      # P
print(text[-1])     # n
print(text[1:4])    # yth
print(text[::-1])   # nohtyP
print(len(text))    # 6
```

```text
index:       0    1    2    3    4    5
character:   P    y    t    h    o    n
negative:   -6   -5   -4   -3   -2   -1
```

### Slicing

Syntax: sequence[start:stop:step]. Stop is excluded. Negative indices count backward.

| Expression for "Python" | Result |
| --- | --- |
| text[:3] | Pyt |
| text[3:] | hon |
| text[::2] | Pto |
| text[::-1] | nohtyP |

Unlike indexing, ordinary slices safely clip many out-of-range endpoints. A step of zero is invalid.

### Methods

| Method | Example | Result |
| --- | --- | --- |
| lower | "HELLO".lower() | "hello" |
| upper | "hello".upper() | "HELLO" |
| strip | " hi ".strip() | "hi" |
| replace | "cat".replace("c","b") | "bat" |
| split | "a b c".split() | ["a","b","c"] |
| join | "-".join(["a","b"]) | "a-b" |
| find | "hello".find("e") | 1 |
| count | "apple".count("p") | 2 |

Methods return new strings as appropriate; they do not modify the original string. find returns -1 if missing.

### Palindrome by two pointers

```python
text = input("Enter text: ")
left = 0
right = len(text) - 1
is_palindrome = True

while left < right:
    if text[left] != text[right]:
        is_palindrome = False
        break

    left += 1
    right -= 1

print(is_palindrome)
```

For "level", compare l/l then e/e; the middle character needs no match. Case-sensitive and spaces count. O(n) time and O(1) extra variables; reversing with slicing uses O(n) extra string storage.

## 3. Lists

A Python list is a mutable sequence of object references that can grow or shrink. Unlike a C++ vector<int>, a list may contain objects of different types; use consistent element types where the algorithm expects numbers.

```python
nums = [10, 20, 30]
nums[1] = 25
nums.append(40)
print(nums)  # [10, 25, 30, 40]
```

### Input

```python
nums = list(map(int, input().split()))
```

Input: 10 20 30. split creates text tokens, map converts each token to int, and list collects the resulting numbers. The beginner alternative:

```python
nums = []
for token in input().split():
    nums.append(int(token))
```

### Common list operations (typical CPython cost)

| Operation | Meaning | Time |
| --- | --- | --- |
| nums[i] | Read/update index | O(1) |
| len(nums) | Number of elements | O(1) |
| append(x) | Add at end | Amortized O(1) |
| insert(i,x) | Insert before position | O(n) worst |
| pop() | Remove and return last | Amortized O(1) |
| pop(i) | Remove by index | O(n) worst |
| remove(x) | Remove first equal value | O(n) |
| x in nums | Membership | O(n) |
| sort() | Sort in place | O(n log n) worst |
| reverse() | Reverse in place | O(n) |
| copy() | Shallow copy | O(n) |

list.sort() and list.reverse() mutate the list and return None. sorted(nums) creates a new sorted list. pop on an empty list raises IndexError.

### Aliasing vs shallow copy

```python
a = [1, 2]
b = a
b.append(3)
print(a)  # [1, 2, 3]

c = a.copy()
c.append(4)
print(a)  # [1, 2, 3]
```

```text
a ----+
      +----> [1, 2, 3]
b ----+
c ---------> [1, 2, 3, 4]
```

A shallow copy creates a separate outer list; nested mutable objects can remain shared.

### List comprehension

```python
squares = []
for x in range(1, 6):
    squares.append(x * x)

# Equivalent:
squares = [x * x for x in range(1, 6)]
```

Prefer the regular loop when learning logic. Later comprehensions are useful for transforming and filtering collections.

## 4. Tuples

```python
point = (3, 5)
x, y = point
single = (7,)   # comma makes a one-item tuple
print(x, y)
```

Tuples group fixed fields. Tuple slots cannot be reassigned. Parentheses alone around 7 produce an int, not a tuple.

## 5. Sets

```python
values = {1, 2, 2, 3}
values.add(5)
values.discard(2)
print(sorted(values))  # [1, 3, 5]

empty_set = set()
```

Sets are useful for membership and removal of duplicates. Hash-based membership is typically O(1) average, O(n) worst. A set does not guarantee order; use an additional list if original encounter order matters.

| Operation | Meaning |
| --- | --- |
| a.union(b) | Values in either |
| a.intersection(b) | Values in both |
| a.difference(b) | Values in a but not b |
| a.add(x) | Insert |
| a.discard(x) | Remove if present |
| a.remove(x) | Remove; KeyError if absent |

## 6. Dictionaries

A dictionary maps unique hashable keys to values.

```python
student = {"name": "Harsh", "cgpa": 8.2}
student["role"] = "AI/ML"
print(student["name"])
print(student.get("semester", "Unknown"))
```

| Method | Meaning |
| --- | --- |
| d[key] | Get value; KeyError if absent |
| d.get(key, default) | Read safely with fallback |
| d[key] = value | Insert or update |
| d.keys() | Keys view |
| d.values() | Values view |
| d.items() | Key/value pairs |
| d.pop(key, default) | Remove and return value or fallback |

Average hash lookup/update O(1), worst O(n). Insertion order is a language guarantee in Python 3.7+.

### Frequency counting

```python
nums = [2, 1, 2, 3, 1]
frequency = {}

for num in nums:
    frequency[num] = frequency.get(num, 0) + 1

for key, count in frequency.items():
    print(key, count)
```

| Input processed | Dictionary |
| --- | --- |
| 2 | {2:1} |
| 1 | {2:1, 1:1} |
| 2 | {2:2, 1:1} |
| 3 | {2:2, 1:1, 3:1} |
| 1 | {2:2, 1:2, 3:1} |

Expected O(n) time, O(k) extra memory for k distinct keys. This pattern is important for statistics, categorical data and later hashing problems.

## 7. Practice

Programs 9–13: palindrome, list statistics, second largest distinct, frequency dictionary, remove duplicates preserving order. Use loops first, not shortcuts such as max/sum/set conversion, when the exercise asks for underlying logic.

## 8. Rapid revision

- Strings and tuple slots are immutable; lists, sets and dictionaries are mutable.
- Indexing and slicing differ; slicing with [::-1] creates a reversed sequence.
- An empty dictionary is {}; an empty set is set().
- == compares values; is tests object identity.
- Aliasing is not copying. Shallow copying does not recursively copy nested objects.
- To count categories, use frequency.get(key, 0) + 1.
