# Day 18 — Python Standard Library Containers

## 1. Choosing a data structure

Python's collections module provides specialized containers beyond list, tuple, set and dict.

| Need | Container |
|---|---|
| Dynamic indexed sequence | list |
| Unique values, membership | set |
| Key-value lookup | dict |
| Count occurrences | Counter |
| Group elements by keys | defaultdict(list) |
| Efficient operations at both ends | deque |

These are tools for implementing logic; importing a library is not a substitute for understanding the underlying pattern.

## 2. Counter and hashing recap

Counter is a dict subclass for counting hashable objects.

```python
from collections import Counter
statuses = ["ok", "error", "ok", "warning", "error"]
counts = Counter(statuses)
print(counts["ok"])       # 2
print(counts["timeout"])  # 0 (missing key not inserted)
print(counts.most_common(2))  # [('ok', 2), ('error', 2)]
```

Manual equivalent:
```python
freq = {}
for status in statuses:
    freq[status] = freq.get(status, 0) + 1
```

Counting n items is expected O(n) time and O(k) storage for k distinct keys, assuming ordinary hash behavior. Ties in most_common are ordered by first encounter. Counter also supports zero or negative counts if assigned or subtracted; it does not enforce positive-only frequency semantics.

## 3. defaultdict: grouping

```python
from collections import defaultdict
groups = defaultdict(list)
for service, reading in [("api", 20), ("db", 35), ("api", 28)]:
    groups[service].append(reading)
print(dict(groups))
# {'api': [20, 28], 'db': [35]}
```

When groups[key] is missing, the factory list() creates and stores a new list. The factory is a callable, not list(). get(key) behaves like normal dict.get and does not invoke the factory. Accessing a missing key through [] can mutate the dictionary, so avoid unintended lookups.

Another example: defaultdict(int) for frequency counting, where missing keys initialize to 0.

## 4. deque: double-ended queue

```python
from collections import deque
d = deque([10, 20])
d.append(30)      # [10,20,30]
d.appendleft(5)   # [5,10,20,30]
print(d.popleft()) # 5
print(d.pop())     # 30
```

append/pop at the right implement a stack; append/popleft implement a FIFO queue. End operations are approximately O(1). Middle indexing is O(n), so use list for frequent random access.

| Operation | list | deque |
|---|---|---|
| append / pop right | Amortized O(1) append, O(1) pop | O(1) at end |
| insert at 0 / pop(0) | O(n) | O(1) via appendleft/popleft |
| random index | O(1) | O(n) toward middle |

Calling pop/popleft on an empty deque raises IndexError.

## 5. Fixed-length event history

```python
history = deque(maxlen=3)
for value in [10, 20, 30, 40]:
    history.append(value)
print(list(history))  # [20, 30, 40]
```

Appending at one end of a full bounded deque discards the oldest entry at the other end. maxlen=0 retains nothing. Useful for recent telemetry in systems such as SentinelAI, but in-memory history is not durable storage.

```text
events -> counter (frequency)
       -> defaultdict (grouped by service)
       -> deque (latest N events)
```

## 6. Run today's lab

```cmd
python 01_Python/day18_practice.py
python 01_Python/day18_practice.py --test
```

No third-party packages needed. The lab validates inputs and tests missing keys, empty groups, malformed records and bounded history.

## 7. Independent practice

1. Count character occurrences manually, then with Counter. Preserve case unless specified.
2. Group marks by subject; calculate average per group.
3. Use a deque to simulate five arriving jobs and two FIFO removals.
4. Write a function for the most recent four errors. Test capacity zero and fewer than four errors.
5. Explain why a set is inappropriate when frequency matters.

## 8. Handwritten recall

Write one code fragment for each container, the difference between a missing Counter lookup and defaultdict indexing, and why removing from the front of a list requires shifting elements.
