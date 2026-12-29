# Day 15 — All Reference Programs (138–143)

Attempt independently after the pointer gate. Each program is complete C++17. Input is n in 0..100000 and n int values, plus a target/new value where stated. An empty list prints a blank line when traversed. The combined runner reads the program ID first. Memory allocated for nodes is released after processing, including on invalid list input.

## Program 138 — Build and traverse a singly linked list

**Problem:** Read n (0..100000) followed by n integers; print the list in its original order.

**Sample input:**
```text
4
10 20 30 40
```

**Expected output:**
```text
10 20 30 40
```

**Think first:** Follow next until nullptr. Do not move the original head.

**Full working code:**

```cpp
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    explicit Node(int value) : data(value), next(nullptr) {}
};

void clear(Node*& head) {
    while (head != nullptr) {
        Node* old = head;
        head = head->next;
        delete old;
    }
}

bool readList(Node*& head) {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) return false;
    Node* tail = nullptr;
    for (int i = 0; i < n; ++i) {
        int value;
        if (!(cin >> value)) return false;
        Node* node = new Node(value);
        if (head == nullptr) head = node;
        else tail->next = node;
        tail = node;
    }
    return true;
}

void printList(const Node* head) {
    for (const Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur != head) cout << ' ';
        cout << cur->data;
    }
    cout << '\n';
}

void solve(Node*& head) {
    printList(head);
}

int main() {
    Node* head = nullptr;
    if (!readList(head)) {
        cout << "Invalid input\n";
        clear(head);
        return 0;
    }
    solve(head);
    clear(head);
    return 0;
}
```

**Complexity:** O(n) traversal; O(1) extra space. Building the list is O(n) time and O(n) allocated nodes. Input construction and final cleanup both cost O(n).

## Program 139 — Count nodes

**Problem:** Read a list and print its length; an empty list has length zero.

**Sample input:**
```text
3
5 10 20
```

**Expected output:**
```text
3
```

**Think first:** Initialize count once, advance the pointer once per visited node.

**Full working code:**

```cpp
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    explicit Node(int value) : data(value), next(nullptr) {}
};

void clear(Node*& head) {
    while (head != nullptr) {
        Node* old = head;
        head = head->next;
        delete old;
    }
}

bool readList(Node*& head) {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) return false;
    Node* tail = nullptr;
    for (int i = 0; i < n; ++i) {
        int value;
        if (!(cin >> value)) return false;
        Node* node = new Node(value);
        if (head == nullptr) head = node;
        else tail->next = node;
        tail = node;
    }
    return true;
}

void printList(const Node* head) {
    for (const Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur != head) cout << ' ';
        cout << cur->data;
    }
    cout << '\n';
}

void solve(Node*& head) {
    int count = 0;
    for (const Node* cur = head; cur != nullptr; cur = cur->next)
        ++count;
    cout << count << '\n';
}

int main() {
    Node* head = nullptr;
    if (!readList(head)) {
        cout << "Invalid input\n";
        clear(head);
        return 0;
    }
    solve(head);
    clear(head);
    return 0;
}
```

**Complexity:** O(n) time, O(1) extra space. Input construction and final cleanup both cost O(n).

## Program 140 — Search a linked list

**Problem:** Read a list and target; return zero-based index of its first occurrence or -1.

**Sample input:**
```text
5
8 4 9 4 1
4
```

**Expected output:**
```text
1
```

**Think first:** Unlike an array, you cannot directly access list index i.

**Full working code:**

```cpp
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    explicit Node(int value) : data(value), next(nullptr) {}
};

void clear(Node*& head) {
    while (head != nullptr) {
        Node* old = head;
        head = head->next;
        delete old;
    }
}

bool readList(Node*& head) {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) return false;
    Node* tail = nullptr;
    for (int i = 0; i < n; ++i) {
        int value;
        if (!(cin >> value)) return false;
        Node* node = new Node(value);
        if (head == nullptr) head = node;
        else tail->next = node;
        tail = node;
    }
    return true;
}

void printList(const Node* head) {
    for (const Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur != head) cout << ' ';
        cout << cur->data;
    }
    cout << '\n';
}

void solve(Node*& head) {
    int target;
    if (!(cin >> target)) { cout << "Invalid input\n"; return; }
    int index = 0;
    for (const Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->data == target) { cout << index << '\n'; return; }
        ++index;
    }
    cout << "-1\n";
}

int main() {
    Node* head = nullptr;
    if (!readList(head)) {
        cout << "Invalid input\n";
        clear(head);
        return 0;
    }
    solve(head);
    clear(head);
    return 0;
}
```

**Complexity:** O(n) time, O(1) extra space. Input construction and final cleanup both cost O(n).

## Program 141 — Insert at the front

**Problem:** Read a list and a new value. Insert one node before the old head and print the updated list.

**Sample input:**
```text
3
20 30 40
10
```

**Expected output:**
```text
10 20 30 40
```

**Think first:** Point the new node to old head before moving head.

**Full working code:**

```cpp
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    explicit Node(int value) : data(value), next(nullptr) {}
};

void clear(Node*& head) {
    while (head != nullptr) {
        Node* old = head;
        head = head->next;
        delete old;
    }
}

bool readList(Node*& head) {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) return false;
    Node* tail = nullptr;
    for (int i = 0; i < n; ++i) {
        int value;
        if (!(cin >> value)) return false;
        Node* node = new Node(value);
        if (head == nullptr) head = node;
        else tail->next = node;
        tail = node;
    }
    return true;
}

void printList(const Node* head) {
    for (const Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur != head) cout << ' ';
        cout << cur->data;
    }
    cout << '\n';
}

void solve(Node*& head) {
    int value;
    if (!(cin >> value)) { cout << "Invalid input\n"; return; }
    Node* node = new Node(value);
    node->next = head;
    head = node;
    printList(head);
}

int main() {
    Node* head = nullptr;
    if (!readList(head)) {
        cout << "Invalid input\n";
        clear(head);
        return 0;
    }
    solve(head);
    clear(head);
    return 0;
}
```

**Complexity:** O(1) insertion, O(n) printing, O(1) extra space besides the new node. Input construction and final cleanup both cost O(n).

## Program 142 — Insert at the end

**Problem:** Read a list and a new value; append a node and print the updated list.

**Sample input:**
```text
3
10 20 30
40
```

**Expected output:**
```text
10 20 30 40
```

**Think first:** What happens when head is nullptr? Otherwise find the final node.

**Full working code:**

```cpp
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    explicit Node(int value) : data(value), next(nullptr) {}
};

void clear(Node*& head) {
    while (head != nullptr) {
        Node* old = head;
        head = head->next;
        delete old;
    }
}

bool readList(Node*& head) {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) return false;
    Node* tail = nullptr;
    for (int i = 0; i < n; ++i) {
        int value;
        if (!(cin >> value)) return false;
        Node* node = new Node(value);
        if (head == nullptr) head = node;
        else tail->next = node;
        tail = node;
    }
    return true;
}

void printList(const Node* head) {
    for (const Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur != head) cout << ' ';
        cout << cur->data;
    }
    cout << '\n';
}

void solve(Node*& head) {
    int value;
    if (!(cin >> value)) { cout << "Invalid input\n"; return; }
    Node* node = new Node(value);
    if (head == nullptr) head = node;
    else {
        Node* cur = head;
        while (cur->next != nullptr) cur = cur->next;
        cur->next = node;
    }
    printList(head);
}

int main() {
    Node* head = nullptr;
    if (!readList(head)) {
        cout << "Invalid input\n";
        clear(head);
        return 0;
    }
    solve(head);
    clear(head);
    return 0;
}
```

**Complexity:** O(n) insertion with only head, O(n) printing; O(1) extra space. With a maintained tail, append takes O(1). Input construction and final cleanup both cost O(n).

## Program 143 — Delete the first node

**Problem:** Read a list, remove its first node, then print the remaining list. For empty list, print EMPTY; a one-node list becomes empty and prints an empty line.

**Sample input:**
```text
4
10 20 30 40
```

**Expected output:**
```text
20 30 40
```

**Think first:** Save the old node, advance head, then delete the old node.

**Full working code:**

```cpp
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    explicit Node(int value) : data(value), next(nullptr) {}
};

void clear(Node*& head) {
    while (head != nullptr) {
        Node* old = head;
        head = head->next;
        delete old;
    }
}

bool readList(Node*& head) {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) return false;
    Node* tail = nullptr;
    for (int i = 0; i < n; ++i) {
        int value;
        if (!(cin >> value)) return false;
        Node* node = new Node(value);
        if (head == nullptr) head = node;
        else tail->next = node;
        tail = node;
    }
    return true;
}

void printList(const Node* head) {
    for (const Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur != head) cout << ' ';
        cout << cur->data;
    }
    cout << '\n';
}

void solve(Node*& head) {
    if (head == nullptr) { cout << "EMPTY\n"; return; }
    Node* old = head;
    head = head->next;
    delete old;
    printList(head);
}

int main() {
    Node* head = nullptr;
    if (!readList(head)) {
        cout << "Invalid input\n";
        clear(head);
        return 0;
    }
    solve(head);
    clear(head);
    return 0;
}
```

**Complexity:** O(1) deletion, O(n) printing, O(1) extra space. Input construction and final cleanup both cost O(n).
