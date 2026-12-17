# Day 03 — All C++ Practice Programs (51–65)

> Placement Academy | C++17 | Reference solutions — attempt each program independently first.

These are **15 complete standalone programs**, continuing the Day 02 numbering. Each code block can be copied into its own .cpp file and compiled. Do not paste all main() functions into one source file. The separate day03_practice.cpp provides a one-file menu runner for the same programs.

## Practice index

| No. | Program |
| ---: | --- |
| 51 | [Swap Two Numbers Using Pointers](#program-51) |
| 52 | [Traverse an Array Using a Pointer](#program-52) |
| 53 | [Calculate Array Sum Using Pointers](#program-53) |
| 54 | [Vector Input and Traversal](#program-54) |
| 55 | [Vector Insertion and Deletion](#program-55) |
| 56 | [Vector Pass by Value vs Pass by Reference](#program-56) |
| 57 | [Sort a Vector Using STL](#program-57) |
| 58 | [Reverse a Vector Using STL](#program-58) |
| 59 | [Find the Second Smallest Distinct Element](#program-59) |
| 60 | [Remove Duplicates from a Sorted Vector](#program-60) |
| 61 | [Left Rotate an Array by One Position](#program-61) |
| 62 | [Left Rotate an Array by K Positions](#program-62) |
| 63 | [Find the Missing Number from 0 to N](#program-63) |
| 64 | [Find the Distinct Union of Two Sorted Arrays](#program-64) |
| 65 | [Find the Distinct Intersection of Two Sorted Arrays](#program-65) |

## How to use this file

1. Read the problem and example; cover the code.
2. Write the logic in 3–5 lines, dry-run the example, and then implement independently.
3. Compare with the reference only after trying for at least 10–15 minutes.
4. Test normal, boundary, empty (when valid) and duplicate cases.
5. Record whether you solved independently, with a hint, or from the reference.

Input is whitespace-separated. Output is intentionally concise for easy testing. Vector programs accept up to 100000 elements and fixed-array exercises up to 100; sorted-array tasks require ascending input. Empty vector output is a blank line. Space complexity refers to working memory excluding input and, where stated, required output.

---

<a id="program-51"></a>
## Program 51 — Swap Two Numbers Using Pointers

**Concept:** Address-of operator (&), dereferencing (*) and changing caller-owned variables.

**Logic:**

1. Read two integers.
2. Pass their addresses to the function.
3. Save the value pointed to by first, exchange values through dereferencing, and print the updated variables.

**Sample input**

```text
10 20
```

**Sample output**

```text
20 10
```

**Complete working C++ code**

```cpp
#include <iostream>
using namespace std;

void swapNumbers(int* first, int* second) {
    int temp = *first;
    *first = *second;
    *second = temp;
}

int main() {
    int a, b;
    if (!(cin >> a >> b)) {
        cout << "Invalid input\n";
        return 0;
    }

    swapNumbers(&a, &b);
    cout << a << " " << b << "\n";
    return 0;
}
```

**Complexity:** Time — O(1) | Space — O(1)

**Revision point:** The caller passes valid addresses; the function changes the values at those addresses, not the pointer addresses.

**Additional test cases:**

| Input (space-separated) | Expected output |
| --- | --- |
| `-5 0` | `0 -5` |
| `8 8` | `8 8` |

---

<a id="program-52"></a>
## Program 52 — Traverse an Array Using a Pointer

**Concept:** Array-to-pointer conversion, p + i, and *(p + i).

**Logic:**

1. Read n values into a fixed-capacity array.
2. Create a pointer to the first element.
3. Dereference p + i for every valid index.

**Sample input**

```text
3
1 2 3
```

**Sample output**

```text
1 2 3
```

**Complete working C++ code**

```cpp
#include <iostream>
using namespace std;

int main() {
    int n;
    if (!(cin >> n) || n < 0 || n > 100) {
        cout << "Invalid size\n";
        return 0;
    }

    int arr[100];
    for (int i = 0; i < n; i++) {
        if (!(cin >> arr[i])) {
            cout << "Invalid input\n";
            return 0;
        }
    }

    int* p = arr;

    for (int i = 0; i < n; i++) {
        if (i > 0) {
            cout << " ";
        }
        cout << *(p + i);
    }
    cout << "\n";
    return 0;
}
```

**Complexity:** Time — O(n) | Space — O(1) auxiliary; fixed input array of 100 integers.

**Revision point:** p + i points to arr[i]. Do not dereference a one-past-the-end pointer.

**Additional test cases:**

| Input (space-separated) | Expected output |
| --- | --- |
| `0` | `(empty line)` |
| `1 -10` | `-10` |
| `101` | `Invalid size` |

---

<a id="program-53"></a>
## Program 53 — Calculate Array Sum Using Pointers

**Concept:** const int*, array length and a running sum.

**Logic:**

1. Read the array.
2. Pass its address and logical size to calculateSum.
3. Traverse using pointer arithmetic; use long long for the sum.

**Sample input**

```text
3
1 2 3
```

**Sample output**

```text
6
```

**Complete working C++ code**

```cpp
#include <iostream>
using namespace std;

long long calculateSum(const int* p, int n) {
    long long sum = 0;

    for (int i = 0; i < n; i++) {
        sum += *(p + i);
    }

    return sum;
}

int main() {
    int n;
    if (!(cin >> n) || n < 0 || n > 100) {
        cout << "Invalid size\n";
        return 0;
    }

    int arr[100];
    for (int i = 0; i < n; i++) {
        if (!(cin >> arr[i])) {
            cout << "Invalid input\n";
            return 0;
        }
    }

    long long sum = calculateSum(arr, n);
    cout << sum << "\n";
    return 0;
}
```

**Complexity:** Time — O(n) | Space — O(1) auxiliary; fixed input array.

**Revision point:** The const pointer-to-int prevents writes through p. An array parameter needs its logical size.

**Additional test cases:**

| Input (space-separated) | Expected output |
| --- | --- |
| `0` | `0` |
| `3 -2 5 -8` | `-5` |
| `2 2147483647 2147483647` | `4294967294` |

---

<a id="program-54"></a>
## Program 54 — Vector Input and Traversal

**Concept:** Creating a vector with n elements; indexed traversal.

**Logic:**

1. Read and validate n.
2. Construct vector<int> nums(n).
3. Read each element, then print in index order.

**Sample input**

```text
3
4 5 6
```

**Sample output**

```text
4 5 6
```

**Complete working C++ code**

```cpp
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) {
        cout << "Invalid size\n";
        return 0;
    }

    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> nums[i])) {
            cout << "Invalid input\n";
            return 0;
        }
    }

    for (int i = 0; i < static_cast<int>(nums.size()); i++) {
        if (i > 0) {
            cout << " ";
        }
        cout << nums[i];
    }
    cout << "\n";
    return 0;
}
```

**Complexity:** Time — O(n) | Space — O(1) auxiliary; O(n) input vector.

**Revision point:** vector<int> nums(n) already has n elements. Do not push_back instead of assigning when reading into this sized vector.

**Additional test cases:**

| Input (space-separated) | Expected output |
| --- | --- |
| `0` | `(empty line)` |
| `1 -3` | `-3` |
| `-1` | `Invalid size` |

---

<a id="program-55"></a>
## Program 55 — Vector Insertion and Deletion

**Concept:** insert(), begin(), pop_back() and positional indexing.

**Logic:**

1. Read the initial vector.
2. Read insertion index and value; allow indices from 0 through n.
3. Insert at that position, then delete the last element and print the vector.

**Sample input**

```text
2
1 3
1 2
```

**Sample output**

```text
1 2
```

**Complete working C++ code**

```cpp
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) {
        cout << "Invalid size\n";
        return 0;
    }

    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> nums[i])) {
            cout << "Invalid input\n";
            return 0;
        }
    }

    int index, value;
    if (!(cin >> index >> value) || index < 0 || index > n) {
        cout << "Invalid index or value\n";
        return 0;
    }

    nums.insert(nums.begin() + index, value);
    nums.pop_back();

    for (int i = 0; i < static_cast<int>(nums.size()); i++) {
        if (i > 0) {
            cout << " ";
        }
        cout << nums[i];
    }
    cout << "\n";
    return 0;
}
```

**Complexity:** Time — O(n) worst case (insertion); pop_back O(1). | Space — O(1) algorithmic working space; vector may allocate O(n) storage during growth.

**Revision point:** Insertion can shift elements and invalidate iterators. pop_back is safe here because insertion happened first.

**Additional test cases:**

| Input (space-separated) | Expected output |
| --- | --- |
| `0 0 7` | `(empty line)` |
| `2 1 2 2 3` | `1 2` |
| `2 1 2 -1 3` | `Invalid index or value` |

---

<a id="program-56"></a>
## Program 56 — Vector Pass by Value vs Pass by Reference

**Concept:** Copy semantics and reference parameters.

**Logic:**

1. Read a vector and call changeByValue, which changes only its local copy.
2. Print the original.
3. Call changeByReference, which updates the original; print again. Empty vectors are handled safely.

**Sample input**

```text
3
10 20 30
```

**Sample output**

```text
After pass by value: 10 20 30
After pass by reference: 100 20 30
```

**Complete working C++ code**

```cpp
#include <iostream>
#include <vector>
using namespace std;

void changeByValue(vector<int> nums) {
    if (!nums.empty()) {
        nums[0] = 100;
    }
}

void changeByReference(vector<int>& nums) {
    if (!nums.empty()) {
        nums[0] = 100;
    }
}

void printVector(const vector<int>& nums) {
    for (int i = 0; i < static_cast<int>(nums.size()); i++) {
        if (i > 0) {
            cout << " ";
        }
        cout << nums[i];
    }
    cout << "\n";
}

int main() {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) {
        cout << "Invalid size\n";
        return 0;
    }

    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> nums[i])) {
            cout << "Invalid input\n";
            return 0;
        }
    }

    changeByValue(nums);
    cout << "After pass by value: ";
    printVector(nums);

    changeByReference(nums);
    cout << "After pass by reference: ";
    printVector(nums);
    return 0;
}
```

**Complexity:** Time — O(n) copying and printing; reference modification itself O(1). | Space — O(n) for the value copy; O(1) for reference modification.

**Revision point:** Use const vector<int>& for read-only access without copying. Use vector<int>& when caller-visible mutation is required.

**Additional test cases:**

| Input (space-separated) | Expected output |
| --- | --- |
| `0` | `After pass by value: ; After pass by reference:` |
| `1 -7` | `After pass by value: -7; After pass by reference: 100` |

---

<a id="program-57"></a>
## Program 57 — Sort a Vector Using STL

**Concept:** std::sort and half-open iterator ranges.

**Logic:**

1. Read the vector.
2. Sort from begin() up to but not including end().
3. Print ascending order.

**Sample input**

```text
5
5 1 3 2 4
```

**Sample output**

```text
1 2 3 4 5
```

**Complete working C++ code**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) {
        cout << "Invalid size\n";
        return 0;
    }

    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> nums[i])) {
            cout << "Invalid input\n";
            return 0;
        }
    }

    sort(nums.begin(), nums.end());

    for (int i = 0; i < static_cast<int>(nums.size()); i++) {
        if (i > 0) {
            cout << " ";
        }
        cout << nums[i];
    }
    cout << "\n";
    return 0;
}
```

**Complexity:** Time — O(n log n) comparisons. | Space — Implementation-dependent sorting workspace; commonly O(log n) stack.

**Revision point:** std::sort changes the original vector. end() is one past the last element and is not dereferenced.

**Additional test cases:**

| Input (space-separated) | Expected output |
| --- | --- |
| `4 2 -1 2 0` | `-1 0 2 2` |
| `0` | `(empty line)` |
| `1 9` | `9` |

---

<a id="program-58"></a>
## Program 58 — Reverse a Vector Using STL

**Concept:** std::reverse and iterators.

**Logic:**

1. Read the vector.
2. Reverse the entire half-open range.
3. Print the reversed vector.

**Sample input**

```text
4
1 2 3 4
```

**Sample output**

```text
4 3 2 1
```

**Complete working C++ code**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) {
        cout << "Invalid size\n";
        return 0;
    }

    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> nums[i])) {
            cout << "Invalid input\n";
            return 0;
        }
    }

    reverse(nums.begin(), nums.end());

    for (int i = 0; i < static_cast<int>(nums.size()); i++) {
        if (i > 0) {
            cout << " ";
        }
        cout << nums[i];
    }
    cout << "\n";
    return 0;
}
```

**Complexity:** Time — O(n) | Space — O(1) auxiliary for in-place reversal.

**Revision point:** Reverse changes order; it does not sort by value.

**Additional test cases:**

| Input (space-separated) | Expected output |
| --- | --- |
| `0` | `(empty line)` |
| `1 8` | `8` |
| `4 2 2 1 -3` | `-3 1 2 2` |

---

<a id="program-59"></a>
## Program 59 — Find the Second Smallest Distinct Element

**Concept:** A linear scan maintaining two candidates and a boolean flag.

**Logic:**

1. If n < 2, no second distinct value exists.
2. Track the smallest and the second distinct smallest candidate.
3. When a new minimum appears, move the previous minimum into second; skip duplicates.

**Sample input**

```text
4
2 2 4 1
```

**Sample output**

```text
2
```

**Complete working C++ code**

```cpp
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) {
        cout << "Invalid size\n";
        return 0;
    }

    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> nums[i])) {
            cout << "Invalid input\n";
            return 0;
        }
    }

    if (n < 2) {
        cout << "No second smallest\n";
        return 0;
    }

    int smallest = nums[0];
    int secondSmallest = nums[0];
    bool hasSecond = false;

    for (int i = 1; i < n; i++) {
        if (nums[i] < smallest) {
            secondSmallest = smallest;
            smallest = nums[i];
            hasSecond = true;
        }
        else if (nums[i] > smallest &&
                 (!hasSecond || nums[i] < secondSmallest)) {
            secondSmallest = nums[i];
            hasSecond = true;
        }
    }

    if (hasSecond) {
        cout << secondSmallest << "\n";
    }
    else {
        cout << "No second smallest\n";
    }
    return 0;
}
```

**Complexity:** Time — O(n) | Space — O(1) auxiliary.

**Revision point:** The second smallest must differ from the minimum. A boolean works even when a legitimate value equals INT_MAX.

**Additional test cases:**

| Input (space-separated) | Expected output |
| --- | --- |
| `4 5 5 5 5` | `No second smallest` |
| `4 -3 -9 -5 -9` | `-5` |
| `2 -2147483648 2147483647` | `2147483647` |
| `0` | `No second smallest` |
| `1 3` | `No second smallest` |

---

<a id="program-60"></a>
## Program 60 — Remove Duplicates from a Sorted Vector

**Concept:** Read/write pointer technique; unique prefix.

**Logic:**

1. Validate that the input is sorted.
2. For nonempty input, initialize write to 1.
3. Compare each read value with the final unique value. Write only new values and print the count plus valid prefix.

**Sample input**

```text
5
1 1 2 2 3
```

**Sample output**

```text
Unique count: 3
1 2 3
```

**Complete working C++ code**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int removeDuplicates(vector<int>& nums) {
    if (nums.empty()) {
        return 0;
    }

    int write = 1;

    for (int read = 1; read < static_cast<int>(nums.size()); read++) {
        if (nums[read] != nums[write - 1]) {
            nums[write] = nums[read];
            write++;
        }
    }

    return write;
}

int main() {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) {
        cout << "Invalid size\n";
        return 0;
    }

    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> nums[i])) {
            cout << "Invalid input\n";
            return 0;
        }
    }

    if (!is_sorted(nums.begin(), nums.end())) {
        cout << "Input must be sorted\n";
        return 0;
    }

    int k = removeDuplicates(nums);
    cout << "Unique count: " << k << "\n";

    for (int i = 0; i < k; i++) {
        if (i > 0) {
            cout << " ";
        }
        cout << nums[i];
    }
    cout << "\n";
    return 0;
}
```

**Complexity:** Time — O(n) | Space — O(1) auxiliary.

**Revision point:** Only positions [0,k) hold the answer. There is no requirement to clear the remaining elements.

**Additional test cases:**

| Input (space-separated) | Expected output |
| --- | --- |
| `0` | `Unique count: 0` |
| `3 -1 -1 -1` | `Unique count: 1; -1` |
| `3 1 2 3` | `Unique count: 3; 1 2 3` |
| `3 2 1 2` | `Input must be sorted` |

---

<a id="program-61"></a>
## Program 61 — Left Rotate an Array by One Position

**Concept:** Save first element and shift left.

**Logic:**

1. Do nothing for an empty vector.
2. Save nums[0].
3. Shift each following element one position left, then restore saved value at the end.

**Sample input**

```text
3
1 2 3
```

**Sample output**

```text
2 3 1
```

**Complete working C++ code**

```cpp
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) {
        cout << "Invalid size\n";
        return 0;
    }

    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> nums[i])) {
            cout << "Invalid input\n";
            return 0;
        }
    }

    if (n > 0) {
        int first = nums[0];

        for (int i = 0; i < n - 1; i++) {
            nums[i] = nums[i + 1];
        }

        nums[n - 1] = first;
    }

    for (int i = 0; i < static_cast<int>(nums.size()); i++) {
        if (i > 0) {
            cout << " ";
        }
        cout << nums[i];
    }
    cout << "\n";
    return 0;
}
```

**Complexity:** Time — O(n) | Space — O(1) auxiliary.

**Revision point:** The loop uses i < n - 1 so i + 1 stays inside the valid range.

**Additional test cases:**

| Input (space-separated) | Expected output |
| --- | --- |
| `0` | `(empty line)` |
| `1 6` | `6` |
| `3 -1 2 -1` | `2 -1 -1` |

---

<a id="program-62"></a>
## Program 62 — Left Rotate an Array by K Positions

**Concept:** Normalize k, then perform three reversals.

**Logic:**

1. Read a nonnegative k.
2. If nonempty, reduce k modulo n to avoid unnecessary rotations.
3. Reverse first k, remaining n-k and then the whole vector.

**Sample input**

```text
4
1 2 3 4
2
```

**Sample output**

```text
3 4 1 2
```

**Complete working C++ code**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) {
        cout << "Invalid size\n";
        return 0;
    }

    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> nums[i])) {
            cout << "Invalid input\n";
            return 0;
        }
    }

    long long k;
    if (!(cin >> k) || k < 0) {
        cout << "Invalid rotation count\n";
        return 0;
    }

    if (n > 0) {
        int shift = static_cast<int>(k % n);

        reverse(nums.begin(), nums.begin() + shift);
        reverse(nums.begin() + shift, nums.end());
        reverse(nums.begin(), nums.end());
    }

    for (int i = 0; i < static_cast<int>(nums.size()); i++) {
        if (i > 0) {
            cout << " ";
        }
        cout << nums[i];
    }
    cout << "\n";
    return 0;
}
```

**Complexity:** Time — O(n) | Space — O(1) auxiliary.

**Revision point:** Test n=0 before k % n. A right rotation has different segment boundaries.

**Additional test cases:**

| Input (space-separated) | Expected output |
| --- | --- |
| `4 1 2 3 4 6` | `3 4 1 2` |
| `3 1 2 3 0` | `1 2 3` |
| `3 1 2 3 3` | `1 2 3` |
| `0 5` | `(empty line)` |
| `1 7 1000000000000` | `7` |
| `2 1 2 -1` | `Invalid rotation count` |

---

<a id="program-63"></a>
## Program 63 — Find the Missing Number from 0 to N

**Concept:** Sum invariant and integer overflow prevention.

**Logic:**

1. Read n distinct values, each in 0..n (uniqueness is an assumed precondition).
2. Calculate expected sum using long long.
3. Subtract the actual sum.

**Sample input**

```text
3
3 0 1
```

**Sample output**

```text
2
```

**Complete working C++ code**

```cpp
#include <iostream>
using namespace std;

int main() {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) {
        cout << "Invalid size\n";
        return 0;
    }

    long long actualSum = 0;

    for (int i = 0; i < n; i++) {
        int value;
        if (!(cin >> value) || value < 0 || value > n) {
            cout << "Value out of range or invalid input\n";
            return 0;
        }

        actualSum += value;
    }

    long long expectedSum = 1LL * n * (n + 1) / 2;
    long long missing = expectedSum - actualSum;

    cout << missing << "\n";
    return 0;
}
```

**Complexity:** Time — O(n) | Space — O(1) auxiliary; values are streamed without storing an array.

**Revision point:** Distinctness is required and is not checked by this constant-space solution. 1LL forces wide multiplication.

**Additional test cases:**

| Input (space-separated) | Expected output |
| --- | --- |
| `0` | `0` |
| `3 1 2 3` | `0` |
| `3 0 1 2` | `3` |
| `1 0` | `1` |
| `2 0 3` | `Value out of range or invalid input` |

---

<a id="program-64"></a>
## Program 64 — Find the Distinct Union of Two Sorted Arrays

**Concept:** Two pointers across arrays, sorted merge, duplicate elimination.

**Logic:**

1. Read the two sorted arrays.
2. Choose the smaller candidate or process equal values once and advance both.
3. Append only when the candidate differs from the last output value; process both remaining tails.

**Sample input**

```text
3 2
1 2 2
2 3
```

**Sample output**

```text
1 2 3
```

**Complete working C++ code**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void appendUnique(vector<int>& result, int value) {
    if (result.empty() || result.back() != value) {
        result.push_back(value);
    }
}

vector<int> findUnion(const vector<int>& first, const vector<int>& second) {
    int i = 0;
    int j = 0;
    int n = static_cast<int>(first.size());
    int m = static_cast<int>(second.size());

    vector<int> result;

    while (i < n && j < m) {
        if (first[i] < second[j]) {
            appendUnique(result, first[i]);
            i++;
        }
        else if (first[i] > second[j]) {
            appendUnique(result, second[j]);
            j++;
        }
        else {
            appendUnique(result, first[i]);
            i++;
            j++;
        }
    }

    while (i < n) {
        appendUnique(result, first[i]);
        i++;
    }

    while (j < m) {
        appendUnique(result, second[j]);
        j++;
    }

    return result;
}

int main() {
    int n, m;
    if (!(cin >> n >> m) || n < 0 || m < 0 ||
        n > 100000 || m > 100000) {
        cout << "Invalid size\n";
        return 0;
    }

    vector<int> first(n);
    vector<int> second(m);

    for (int i = 0; i < n; i++) {
        if (!(cin >> first[i])) {
            cout << "Invalid input\n";
            return 0;
        }
    }

    for (int j = 0; j < m; j++) {
        if (!(cin >> second[j])) {
            cout << "Invalid input\n";
            return 0;
        }
    }

    if (!is_sorted(first.begin(), first.end()) ||
        !is_sorted(second.begin(), second.end())) {
        cout << "Both arrays must be sorted\n";
        return 0;
    }

    vector<int> result = findUnion(first, second);

    for (int index = 0; index < static_cast<int>(result.size()); index++) {
        if (index > 0) {
            cout << " ";
        }
        cout << result[index];
    }
    cout << "\n";
    return 0;
}
```

**Complexity:** Time — O(n + m) | Space — O(1) working space excluding output; O(n + m) worst-case output storage.

**Revision point:** The remaining tails must be included in the union. Deduplicate every candidate, including those in the tails.

**Additional test cases:**

| Input (space-separated) | Expected output |
| --- | --- |
| `0 3 -2 -2 0` | `-2 0` |
| `3 0 1 1 2` | `1 2` |
| `0 0` | `(empty line)` |
| `2 2 3 3 3 3` | `3` |
| `2 1 2 1 3` | `Both arrays must be sorted` |

---

<a id="program-65"></a>
## Program 65 — Find the Distinct Intersection of Two Sorted Arrays

**Concept:** Two pointers and skipping nonmatching smaller values.

**Logic:**

1. Read the two sorted arrays.
2. Advance the pointer with the smaller value; when equal, record a new common value and advance both.
3. Stop once one array ends.

**Sample input**

```text
3 2
1 2 2
2 3
```

**Sample output**

```text
2
```

**Complete working C++ code**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> findIntersection(const vector<int>& first,
                             const vector<int>& second) {
    int i = 0;
    int j = 0;
    int n = static_cast<int>(first.size());
    int m = static_cast<int>(second.size());

    vector<int> result;

    while (i < n && j < m) {
        if (first[i] < second[j]) {
            i++;
        }
        else if (first[i] > second[j]) {
            j++;
        }
        else {
            if (result.empty() || result.back() != first[i]) {
                result.push_back(first[i]);
            }

            i++;
            j++;
        }
    }

    return result;
}

int main() {
    int n, m;
    if (!(cin >> n >> m) || n < 0 || m < 0 ||
        n > 100000 || m > 100000) {
        cout << "Invalid size\n";
        return 0;
    }

    vector<int> first(n);
    vector<int> second(m);

    for (int i = 0; i < n; i++) {
        if (!(cin >> first[i])) {
            cout << "Invalid input\n";
            return 0;
        }
    }

    for (int j = 0; j < m; j++) {
        if (!(cin >> second[j])) {
            cout << "Invalid input\n";
            return 0;
        }
    }

    if (!is_sorted(first.begin(), first.end()) ||
        !is_sorted(second.begin(), second.end())) {
        cout << "Both arrays must be sorted\n";
        return 0;
    }

    vector<int> result = findIntersection(first, second);

    for (int index = 0; index < static_cast<int>(result.size()); index++) {
        if (index > 0) {
            cout << " ";
        }
        cout << result[index];
    }
    cout << "\n";
    return 0;
}
```

**Complexity:** Time — O(n + m) | Space — O(1) working space excluding output; O(min(n,m)) worst-case output storage.

**Revision point:** Intersection does not process leftover tails: no common value can exist after one input is exhausted.

**Additional test cases:**

| Input (space-separated) | Expected output |
| --- | --- |
| `4 4 1 2 2 4 2 2 3 4` | `2 4` |
| `2 2 -4 -1 0 2` | `(empty line)` |
| `0 2 1 2` | `(empty line)` |
| `0 0` | `(empty line)` |
| `2 2 1 1 1 1` | `1` |
| `1 2 1 2 1` | `Both arrays must be sorted` |

---

## Final assessment (without opening the code)

- Explain why swapping pointer variables alone cannot swap caller-owned integers.
- Predict the output of program 56 before execution.
- Implement programs 59, 60, 62 and 65 independently using new inputs.
- State the invariant and complexity of each solution.
- Reattempt all incorrect programs after a break. Record the attempt type honestly.
