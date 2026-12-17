# Day 03 — C++ STL, Pair, Vectors and Algorithms
**AI Engineer Journey | Harsh Kumar | C++17 / Striver A2Z foundations**

> High-priority practical topic. Type each example and predict its output first. Learn what an operation does before using it as a shortcut in DSA.

## 1. What is STL?

The Standard Template Library is the commonly used name for the generic containers, iterators, algorithms and related tools within the C++ standard library. Templates let reusable code operate on different types.

```mermaid
flowchart TD
 A[STL] --> B[Containers: store data]
 A --> C[Iterators: access positions]
 A --> D[Algorithms: process ranges]
 A --> E[Function objects: customize behavior]
 B --> F[vector, set, map, deque]
 C --> G[begin, end]
 D --> H[sort, find, reverse]
```

Example: the vector stores integers, iterators specify its range, and sort rearranges the elements.

```cpp
#include <vector>
#include <algorithm>
std::vector<int> nums = {3, 1, 2};
std::sort(nums.begin(), nums.end());
```

Result: [1,2,3]. Vectors and STL algorithms are today's focus. Lists, maps, sets, stacks and queues will be taught when relevant.

## 2. Pair

A std::pair stores two values, potentially of different types, together. Include <utility>.

```cpp
#include <iostream>
#include <utility>
using namespace std;

int main(){
    pair<int, int> p = {10, 20};
    cout << p.first << " " << p.second << endl;

    pair<int, double> marks = {101, 85.5};
    cout << marks.first << " " << marks.second;

    return 0;
}
```

Output:
```text
10 20
101 85.5
```

Useful for coordinates, value-index pairs and returning two related values. make_pair(10,20) constructs a pair through type deduction; pair<int,int> explicitly declares the type.

**Header and namespace note:** The short snippets below assume the appropriate headers
and `using namespace std;` are already present in a complete program. The full
standalone examples and all practice programs include their own headers.

## 3. What is a vector?

A std::vector<T> is a dynamically sized sequence container that manages storage and (except vector<bool>'s special representation) stores elements contiguously.

| Built-in array | Vector |
|---|---|
| Fixed size | Size can change |
| int arr[5] | vector<int> nums |
| Size usually supplied separately | nums.size() |
| Cannot automatically grow | push_back() can grow storage |
| Indexing without checks | [] unchecked, at() checked |
| Ordinary array parameter becomes pointer | Copy or reference parameter possible |

Include <vector>. A vector's **size** is the number of live elements; **capacity** is the number of elements its current storage can accommodate before reallocation is needed for growth.

## 4. Declaration and initialization

```cpp
vector<int> a;                 // empty
vector<int> b(5);              // five zeros
vector<int> c(5, 10);          // five copies of 10
vector<int> d = {1, 2, 3};      // three elements
vector<int> e(d);              // independent copy
vector<int> f(d.begin(), d.end()); // range copy
```

Do not confuse vector<int> b(5) with vector<int> b{5}. Parentheses create five zero-initialized ints; braces create one int equal to 5.

## 5. Input and traversal

```cpp
#include <iostream>
#include <vector>
using namespace std;

int main(){
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) {
        cout << "Invalid size";
        return 0;
    }

    vector<int> nums(n);

    for(int i = 0; i < n; i++){
        if (!(cin >> nums[i])) {
            cout << "Invalid input";
            return 0;
        }
    }

    for(int i = 0; i < n; i++){
        cout << nums[i] << " ";
    }

    return 0;
}
```

Input: 3 followed by 10 20 30. Output: 10 20 30.

Do not index into an empty vector expecting it to grow automatically.

```cpp
vector<int> nums;
nums.push_back(10); // creates first element
// nums[0] = 10; would be invalid BEFORE push_back
```

## 6. Common vector operations

| Operation | Meaning | Typical complexity for int |
|---|---|---|
| size() | Number of elements | O(1) |
| capacity() | Storage capacity | O(1) |
| empty() | Whether size is zero | O(1) |
| push_back(x) | Append one element | Amortized O(1), worst O(n) |
| emplace_back(args...) | Construct element at end | Amortized O(1), worst O(n) |
| pop_back() | Remove last element | O(1); non-empty required |
| insert(pos,x) | Insert before iterator pos | O(n) worst |
| erase(pos) | Remove at iterator pos | O(n) worst |
| erase(first,last) | Remove half-open range | O(n) worst |
| clear() | Destroy/remove elements | O(n) upper bound |
| reserve(k) | Request capacity at least k | O(n) worst; does not change size |
| resize(k) | Change size | Depends on changed elements and possible reallocation |

**Amortized O(1):** Many appends are cheap; occasional growth allocates new storage and moves or copies elements. Across a sequence of appends, average cost per append is constant in amortized analysis. This is different from a probabilistic average case.

### Demonstration

```cpp
vector<int> nums = {10, 20, 30};
nums.push_back(40);                  // 10 20 30 40
nums.insert(nums.begin() + 1, 15);   // 10 15 20 30 40
nums.erase(nums.begin() + 2);        // 10 15 30 40
nums.pop_back();                     // 10 15 30
cout << nums.size();                 // 3
```

## 7. Element access and bounds

| Method | Meaning |
|---|---|
| nums[i] | Access element i; caller must ensure valid index |
| nums.at(i) | Checked access; throws std::out_of_range if invalid |
| nums.front() | First element (non-empty) |
| nums.back() | Last element (non-empty) |
| nums.data() | Pointer to contiguous element buffer (ordinary vector<T>) |

```cpp
vector<int> nums = {10, 20, 30};
if(!nums.empty()){
    cout << nums.front() << " " << nums.back();
}
```

Output: 10 30.

size() returns an unsigned size type. Avoid subtracting 1 from size() for an empty vector; for these bounded exercises, convert to int explicitly when necessary.

## 8. Size vs capacity

```cpp
vector<int> v = {1, 2, 3};
v.reserve(10); // capacity >= 10, size remains 3
v.resize(5);  // size=5, adds two zero-initialized ints
```

```text
size = 3, capacity >= 10
[1][2][3][unused storage ..............]
 Only first three indices are valid.
```

Capacity is not the number of accessible elements. Growth strategy and exact capacity are implementation-dependent.

## 9. Iterators

An iterator is a generalization of a pointer used to refer to positions in a sequence. A vector iterator supports efficient random access.

begin() refers to first element if non-empty. end() is one position past last. The standard half-open range [begin,end) includes the first position and excludes end.

```text
 [10]     [20]     [30]      (past end)
   ^                           ^
 begin                        end
```

### Three ways of traversing a vector

**Index based (best while learning array logic):**
```cpp
for(int i = 0; i < static_cast<int>(nums.size()); i++){
    cout << nums[i] << " ";
}
```

**Range-based:**
```cpp
for(int num : nums){
    cout << num << " ";
}
```

Here `nums` is the entire vector; `num` is a new local variable assigned the current
element on each iteration. For `nums = {4, 5, 6}`, `num` becomes 4, then 5, then 6.
It is equivalent in effect to:

```cpp
for (int i = 0; i < static_cast<int>(nums.size()); i++) {
    int num = nums[i];
    cout << num << " ";
}
```

Use the ordinary indexed loop when the index is needed or when learning the logic.
Range-based loops are optional; they are not required for LeetCode.

**Iterator based:**
```cpp
for(auto it = nums.begin(); it != nums.end(); ++it){
    cout << *it << " ";
}
```

auto deduces the type from the initializer. it is not an index. *it accesses the element. Do not dereference end().

Use int& num to modify original elements; use const int& num for read-only access (especially valuable for larger objects than int).

### Iterator invalidation

If a vector reallocates, all previous element pointers, references and iterators become invalid. Without reallocation, insert/erase can still invalidate iterators/references at and after affected positions (and old end). Reacquire iterators after mutation. Do not push_back in a range-based loop over the same vector.

## 10. STL algorithms

Include <algorithm>.

| Algorithm | Example | Time |
|---|---|---|
| sort | sort(v.begin(), v.end()) | O(n log n) comparisons |
| reverse | reverse(v.begin(), v.end()) | O(n) |
| find | find(v.begin(), v.end(), x) | O(n) worst |
| count | count(v.begin(), v.end(), x) | O(n) |
| min_element | min_element(v.begin(), v.end()) | O(n) |
| max_element | max_element(v.begin(), v.end()) | O(n) |
| is_sorted | is_sorted(v.begin(), v.end()) | O(n) worst |

### Sorting

```cpp
vector<int> v = {3, 1, 2};
sort(v.begin(), v.end()); // ascending: 1 2 3
sort(v.rbegin(), v.rend()); // descending: 3 2 1
```

sort modifies input and does not promise stable ordering of equal elements. Learn sorting algorithms separately rather than claiming that using sort demonstrates knowledge of their logic.

### Find

```cpp
auto it = find(v.begin(), v.end(), 2);
if(it != v.end()){
    cout << "Found at index: " << it - v.begin();
}
else{
    cout << "Not found";
}
```

find returns an iterator, not the element or index. Check it before dereferencing.

### Min and max element

```cpp
if(!v.empty()){
    cout << *min_element(v.begin(), v.end()) << endl;
    cout << *max_element(v.begin(), v.end());
}
```

For an empty range, these return end; dereferencing is invalid.

## 11. Passing vectors to functions

```cpp
void byValue(vector<int> nums){
    if(!nums.empty()) nums[0] = 100;
}

void byReference(vector<int>& nums){
    if(!nums.empty()) nums[0] = 100;
}

void readOnly(const vector<int>& nums){
    for(int x : nums) cout << x << " ";
}
```

| Form | Copies n elements? | Changes caller? |
|---|---|---|
| vector<int> nums | Yes for ordinary lvalue argument | No through its separate copy |
| vector<int>& nums | No | Yes if modified |
| const vector<int>& nums | No | Cannot modify through this parameter |

This explains LeetCode signatures such as vector<int>& nums and why pass-by-value can add O(n) time and space. Returning a vector by value can use moves/copy elision in suitable cases; returning a reference parameter by value may copy. Analyze the actual code.

## 12. Mini practice — build skill without shortcuts

1. Construct vector from user input (Program 54).
2. Insert at a valid index, erase last (Program 55).
3. Predict caller values from two functions (Program 56).
4. Sort ascending and descending (Program 57).
5. Reverse with STL and compare with manual two pointers (Program 58).
6. Find a value, print its index or "not found".
7. Write your own minimum scan, then verify with min_element.

## 13. Common mistakes

- Confusing capacity with size.
- Accessing vector[0] on an empty vector.
- Using end() as last element.
- Calling pop_back() when empty.
- Forgetting <vector>, <algorithm> or <utility>.
- Treating a copied element in range-based for as a reference.
- Using an old iterator after insertion or reallocation.
- Assuming every vector append is worst-case O(1).
- Sorting input even when the task requires preservation.

## 14. Viva and quick revision

| Question | Answer |
|---|---|
| What is STL? | Generic containers, iterators and algorithms in the standard library |
| What is a vector? | Dynamically sized sequence storing ordinary elements contiguously |
| size vs capacity? | Number of elements versus available storage slots |
| begin vs end? | First position versus past-the-end sentinel |
| Why push_back amortized O(1)? | Occasional reallocations spread across many appends |
| Which parameter for read-only vector? | const vector<int>& |
| Does sort return a sorted vector? | No, it sorts the supplied range in place |

Revision: Day 04 ___ | Day 07 ___ | Day 14 ___ | Day 30 ___
