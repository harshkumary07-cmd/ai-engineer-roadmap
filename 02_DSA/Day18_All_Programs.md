# Day 18 — All Reference Programs (156–161)

Every code block is standalone C++17. Attempt independently first. For combined runner, enter program ID on its own line, then the sample input. The array implementation uses a preallocated vector as an array; the linked and STL variants use the same exercise-only logical capacity. The command runner validates before calling methods. Outputs are streamed; if later input is invalid, already printed results remain.

## Program 156 — Implement stack using array storage

**Problem:** Read logical capacity and command count (both 0..100000), then commands push x, pop, top, size, empty. Push prints OK/Full; pop removes and prints top, top only reads; empty pop/top prints Empty; empty reports YES/NO. Invalid command/input prints Invalid input and stops.

**Think first:** Keep a count of used slots; the top index is used - 1.

**Sample input:**
```text
2 9
push 10
push 20
push 30
top
pop
size
empty
pop
pop
```

**Expected output:**
```text
OK
OK
Full
20
20
1
NO
10
Empty
```

**Complexity:** O(1) per operation after O(capacity) initialization; O(capacity) storage.

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <stack>
#include <string>
#include <limits>
#include <utility>
using namespace std;

class ArrayStack {
    vector<int> data;  // Preallocated array-like storage, not resized.
    int used = 0;
public:
    explicit ArrayStack(int capacity) : data(capacity) {}
    int size() const { return used; }
    // The caller checks capacity and emptiness before using these methods.
    void push(int value) { data[used++] = value; }
    int top() const { return data[used - 1]; }
    void pop() { --used; }
};
// The command interface deliberately uses a logical capacity for every stack.
// push x prints OK or Full; pop/top print a value or Empty.
template <class StackType, bool HasMin = false>
void runCommands() {
    int capacity, q;
    if (!(cin >> capacity >> q) || capacity < 0 || capacity > 100000 ||
        q < 0 || q > 100000) {
        cout << "Invalid input\n";
        return;
    }
    StackType st(capacity);
    for (int i = 0; i < q; ++i) {
        string op;
        if (!(cin >> op)) {
            cout << "Invalid input\n";
            return;
        }
        if (op == "push") {
            int value;
            if (!(cin >> value)) {
                cout << "Invalid input\n";
                return;
            }
            if (st.size() == capacity) cout << "Full\n";
            else {
                st.push(value);
                cout << "OK\n";
            }
        } else if (op == "pop" || op == "top") {
            if (st.size() == 0) cout << "Empty\n";
            else {
                cout << st.top() << '\n';
                if (op == "pop") st.pop();
            }
        } else if (op == "size") {
            cout << st.size() << '\n';
        } else if (op == "empty") {
            cout << (st.size() == 0 ? "YES" : "NO") << '\n';
        } else if (op == "min" && HasMin) {
            if constexpr (HasMin) {
                if (st.size() == 0) cout << "Empty\n";
                else cout << st.minimum() << '\n';
            }
        } else {
            cout << "Invalid input\n";
            return;
        }
    }
}

int main() {
    runCommands<ArrayStack>();
    return 0;
}
```

## Program 157 — Implement stack using linked list

**Problem:** Read logical capacity and command count (both 0..100000), then commands push x, pop, top, size, empty. Push prints OK/Full; pop removes and prints top, top only reads; empty pop/top prints Empty; empty reports YES/NO. Invalid command/input prints Invalid input and stops.

**Think first:** Head is top. On pop save old head, advance and delete it.

**Sample input:**
```text
2 9
push 10
push 20
push 30
top
pop
size
empty
pop
pop
```

**Expected output:**
```text
OK
OK
Full
20
20
1
NO
10
Empty
```

**Complexity:** O(1) per stack operation; O(n) storage for n active nodes; O(n) cleanup.

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <stack>
#include <string>
#include <limits>
#include <utility>
using namespace std;

class LinkedStack {
    struct Node {
        int data;
        Node* next;
    };
    Node* head = nullptr;
    int used = 0;
public:
    explicit LinkedStack(int /*capacity*/) {}
    // Prevent shallow copies of the owning pointer.
    LinkedStack(const LinkedStack&) = delete;
    LinkedStack& operator=(const LinkedStack&) = delete;
    ~LinkedStack() {
        while (head != nullptr) pop();
    }
    int size() const { return used; }
    void push(int value) {
        head = new Node{value, head};
        ++used;
    }
    int top() const { return head->data; }
    void pop() {
        Node* victim = head;
        head = head->next;
        delete victim;
        --used;
    }
};
// The command interface deliberately uses a logical capacity for every stack.
// push x prints OK or Full; pop/top print a value or Empty.
template <class StackType, bool HasMin = false>
void runCommands() {
    int capacity, q;
    if (!(cin >> capacity >> q) || capacity < 0 || capacity > 100000 ||
        q < 0 || q > 100000) {
        cout << "Invalid input\n";
        return;
    }
    StackType st(capacity);
    for (int i = 0; i < q; ++i) {
        string op;
        if (!(cin >> op)) {
            cout << "Invalid input\n";
            return;
        }
        if (op == "push") {
            int value;
            if (!(cin >> value)) {
                cout << "Invalid input\n";
                return;
            }
            if (st.size() == capacity) cout << "Full\n";
            else {
                st.push(value);
                cout << "OK\n";
            }
        } else if (op == "pop" || op == "top") {
            if (st.size() == 0) cout << "Empty\n";
            else {
                cout << st.top() << '\n';
                if (op == "pop") st.pop();
            }
        } else if (op == "size") {
            cout << st.size() << '\n';
        } else if (op == "empty") {
            cout << (st.size() == 0 ? "YES" : "NO") << '\n';
        } else if (op == "min" && HasMin) {
            if constexpr (HasMin) {
                if (st.size() == 0) cout << "Empty\n";
                else cout << st.minimum() << '\n';
            }
        } else {
            cout << "Invalid input\n";
            return;
        }
    }
}

int main() {
    runCommands<LinkedStack>();
    return 0;
}
```

## Program 158 — Use C++ STL stack

**Problem:** Read logical capacity and command count (both 0..100000), then commands push x, pop, top, size, empty. Push prints OK/Full; pop removes and prints top, top only reads; empty pop/top prints Empty; empty reports YES/NO. Invalid command/input prints Invalid input and stops.

**Think first:** Check empty before top or pop. STL pop has no return value.

**Sample input:**
```text
2 9
push 10
push 20
push 30
top
pop
size
empty
pop
pop
```

**Expected output:**
```text
OK
OK
Full
20
20
1
NO
10
Empty
```

**Complexity:** O(1) per operation with default deque backing; O(n) active element storage.

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <stack>
#include <string>
#include <limits>
#include <utility>
using namespace std;

class STLStack {
    stack<int> data;
public:
    explicit STLStack(int /*capacity*/) {}
    int size() const { return static_cast<int>(data.size()); }
    void push(int value) { data.push(value); }
    int top() const { return data.top(); }
    void pop() { data.pop(); }
};
// The command interface deliberately uses a logical capacity for every stack.
// push x prints OK or Full; pop/top print a value or Empty.
template <class StackType, bool HasMin = false>
void runCommands() {
    int capacity, q;
    if (!(cin >> capacity >> q) || capacity < 0 || capacity > 100000 ||
        q < 0 || q > 100000) {
        cout << "Invalid input\n";
        return;
    }
    StackType st(capacity);
    for (int i = 0; i < q; ++i) {
        string op;
        if (!(cin >> op)) {
            cout << "Invalid input\n";
            return;
        }
        if (op == "push") {
            int value;
            if (!(cin >> value)) {
                cout << "Invalid input\n";
                return;
            }
            if (st.size() == capacity) cout << "Full\n";
            else {
                st.push(value);
                cout << "OK\n";
            }
        } else if (op == "pop" || op == "top") {
            if (st.size() == 0) cout << "Empty\n";
            else {
                cout << st.top() << '\n';
                if (op == "pop") st.pop();
            }
        } else if (op == "size") {
            cout << st.size() << '\n';
        } else if (op == "empty") {
            cout << (st.size() == 0 ? "YES" : "NO") << '\n';
        } else if (op == "min" && HasMin) {
            if constexpr (HasMin) {
                if (st.size() == 0) cout << "Empty\n";
                else cout << st.minimum() << '\n';
            }
        } else {
            cout << "Invalid input\n";
            return;
        }
    }
}

int main() {
    runCommands<STLStack>();
    return 0;
}
```

## Program 159 — Reverse a text line using stack

**Problem:** Read one line of ASCII text (spaces allowed, at most 100000 bytes); reverse its characters. An empty line gives empty output.

**Think first:** Push each character, then repeatedly print and pop.

**Sample input:**
```text
hello world
```

**Expected output:**
```text
dlrow olleh
```

**Complexity:** O(n) time, O(n) auxiliary space.

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <stack>
#include <string>
#include <limits>
#include <utility>
using namespace std;

void solve159() {
    string text;
    if (!getline(cin, text) || text.size() > 100000) {
        cout << "Invalid input\n";
        return;
    }
    stack<char> chars;
    for (char ch : text) chars.push(ch);
    while (!chars.empty()) {
        cout << chars.top();
        chars.pop();
    }
    cout << '\n';
}

int main() {
    solve159();
    return 0;
}
```

## Program 160 — Check balanced brackets

**Problem:** Read one line containing only ()[]{} (at most 100000 characters). Empty line is balanced. Output YES/NO; other characters are invalid.

**Think first:** Push openers, match each closer with the most recent opener, and ensure nothing remains.

**Sample input:**
```text
{[()]}
```

**Expected output:**
```text
YES
```

**Complexity:** O(n) time, O(n) auxiliary space.

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <stack>
#include <string>
#include <limits>
#include <utility>
using namespace std;

bool matches(char open, char close) {
    return (open == '(' && close == ')') ||
           (open == '[' && close == ']') ||
           (open == '{' && close == '}');
}

void solve160() {
    string text;
    if (!getline(cin, text) || text.size() > 100000) {
        cout << "Invalid input\n";
        return;
    }
    for (char ch : text) {
        if (ch != '(' && ch != ')' && ch != '[' && ch != ']' &&
            ch != '{' && ch != '}') {
            cout << "Invalid input\n";
            return;
        }
    }
    stack<char> pending;
    for (char ch : text) {
        if (ch == '(' || ch == '[' || ch == '{') {
            pending.push(ch);
        } else {
            if (pending.empty() || !matches(pending.top(), ch)) {
                cout << "NO\n";
                return;
            }
            pending.pop();
        }
    }
    cout << (pending.empty() ? "YES" : "NO") << '\n';
}

int main() {
    solve160();
    return 0;
}
```

## Program 161 — Design a minimum stack

**Problem:** Read logical capacity and command count (both 0..100000), then commands push x, pop, top, size, empty. Push prints OK/Full; pop removes and prints top, top only reads; empty pop/top prints Empty; empty reports YES/NO. Invalid command/input prints Invalid input and stops. Also accept min, which prints the current minimum or Empty.

**Think first:** Store the minimum so far alongside each pushed value, including duplicates.

**Sample input:**
```text
5 10
push 3
push 1
push 1
min
pop
min
pop
min
top
size
```

**Expected output:**
```text
OK
OK
OK
1
1
1
1
3
3
1
```

**Complexity:** O(1) per operation; O(n) storage.

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <stack>
#include <string>
#include <limits>
#include <utility>
using namespace std;

class MinStack {
    stack<pair<int, int>> data;  // (value, minimum through this entry)
public:
    explicit MinStack(int /*capacity*/) {}
    int size() const { return static_cast<int>(data.size()); }
    void push(int value) {
        int low = value;
        if (!data.empty() && data.top().second < low)
            low = data.top().second;
        data.push({value, low});
    }
    int top() const { return data.top().first; }
    int minimum() const { return data.top().second; }
    void pop() { data.pop(); }
};
// The command interface deliberately uses a logical capacity for every stack.
// push x prints OK or Full; pop/top print a value or Empty.
template <class StackType, bool HasMin = false>
void runCommands() {
    int capacity, q;
    if (!(cin >> capacity >> q) || capacity < 0 || capacity > 100000 ||
        q < 0 || q > 100000) {
        cout << "Invalid input\n";
        return;
    }
    StackType st(capacity);
    for (int i = 0; i < q; ++i) {
        string op;
        if (!(cin >> op)) {
            cout << "Invalid input\n";
            return;
        }
        if (op == "push") {
            int value;
            if (!(cin >> value)) {
                cout << "Invalid input\n";
                return;
            }
            if (st.size() == capacity) cout << "Full\n";
            else {
                st.push(value);
                cout << "OK\n";
            }
        } else if (op == "pop" || op == "top") {
            if (st.size() == 0) cout << "Empty\n";
            else {
                cout << st.top() << '\n';
                if (op == "pop") st.pop();
            }
        } else if (op == "size") {
            cout << st.size() << '\n';
        } else if (op == "empty") {
            cout << (st.size() == 0 ? "YES" : "NO") << '\n';
        } else if (op == "min" && HasMin) {
            if constexpr (HasMin) {
                if (st.size() == 0) cout << "Empty\n";
                else cout << st.minimum() << '\n';
            }
        } else {
            cout << "Invalid input\n";
            return;
        }
    }
}

int main() {
    runCommands<MinStack, true>();
    return 0;
}
```
