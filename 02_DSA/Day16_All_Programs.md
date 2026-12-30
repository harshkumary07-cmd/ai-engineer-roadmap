# Day 16 — All Reference Programs (144–149)

Attempt before viewing solutions. All examples use C++17. For 144–148, read n (0..100000) and n integer values before any extra arguments. Empty list output is a blank line. Invalid input prints Invalid input. The combined runner reads the program number first.

## Program 144 — Insert at a zero-based position

**Task:** Read position and new value. Valid insertion positions are 0 through the current length (inclusive).

**Think first:** Find the predecessor; connect the new node to its successor before changing the predecessor link.

**Sample input:**
```text
3
10 20 30
1 15
```

**Expected output:**
```text
10 15 20 30
```

**Complexity:** O(n) worst-case operation time and O(1) auxiliary space, excluding the existing list. Building/printing/clearing the list also costs O(n).

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <unordered_map>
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

bool insertAt(Node*& head, int pos, int value) {
    if (pos < 0) return false;
    if (pos == 0) {
        Node* node = new Node(value);
        node->next = head;
        head = node;
        return true;
    }
    Node* prev = head;
    for (int i = 1; i < pos && prev != nullptr; ++i)
        prev = prev->next;
    if (prev == nullptr) return false;
    Node* node = new Node(value);
    node->next = prev->next;
    prev->next = node;
    return true;
}

void solve144(Node*& head) {
    int pos, value;
    if (!(cin >> pos >> value) || !insertAt(head, pos, value)) {
        cout << "Invalid input\n";
        return;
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
    solve144(head);
    clear(head);
    return 0;
}
```

## Program 145 — Delete at a zero-based position

**Task:** Read the position. Valid positions are 0 through length - 1.

**Think first:** Save the removed node, bypass it, delete it exactly once.

**Sample input:**
```text
4
10 20 30 40
2
```

**Expected output:**
```text
10 20 40
```

**Complexity:** O(n) worst-case operation time and O(1) auxiliary space, excluding the existing list. Building/printing/clearing the list also costs O(n).

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <unordered_map>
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

bool eraseAt(Node*& head, int pos) {
    if (pos < 0 || head == nullptr) return false;
    if (pos == 0) {
        Node* victim = head;
        head = head->next;
        delete victim;
        return true;
    }
    Node* prev = head;
    for (int i = 1; i < pos && prev != nullptr; ++i)
        prev = prev->next;
    if (prev == nullptr || prev->next == nullptr) return false;
    Node* victim = prev->next;
    prev->next = victim->next;
    delete victim;
    return true;
}

void solve145(Node*& head) {
    int pos;
    if (!(cin >> pos) || !eraseAt(head, pos)) {
        cout << "Invalid input\n";
        return;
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
    solve145(head);
    clear(head);
    return 0;
}
```

## Program 146 — Delete the tail

**Task:** Delete the final node. An empty list remains empty.

**Think first:** Handle an empty list and a single node before dereferencing next->next.

**Sample input:**
```text
3
10 20 30
```

**Expected output:**
```text
10 20
```

**Complexity:** O(n) worst-case operation time and O(1) auxiliary space, excluding the existing list. Building/printing/clearing the list also costs O(n).

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <unordered_map>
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

void solve146(Node*& head) {
    if (head == nullptr) {
        printList(head);
        return;
    }
    if (head->next == nullptr) {
        delete head;
        head = nullptr;
        printList(head);
        return;
    }
    Node* prev = head;
    while (prev->next->next != nullptr)
        prev = prev->next;
    delete prev->next;
    prev->next = nullptr;
    printList(head);
}

int main() {
    Node* head = nullptr;
    if (!readList(head)) {
        cout << "Invalid input\n";
        clear(head);
        return 0;
    }
    solve146(head);
    clear(head);
    return 0;
}
```

## Program 147 — Remove first occurrence of a value

**Task:** Read a target. Remove only its first occurrence; leave the list unchanged if absent.

**Think first:** Handle the head, then inspect each predecessor’s next node.

**Sample input:**
```text
5
4 7 4 9 4
4
```

**Expected output:**
```text
7 4 9 4
```

**Complexity:** O(n) worst-case operation time and O(1) auxiliary space, excluding the existing list. Building/printing/clearing the list also costs O(n).

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <unordered_map>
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

void solve147(Node*& head) {
    int target;
    if (!(cin >> target)) {
        cout << "Invalid input\n";
        return;
    }
    if (head != nullptr && head->data == target) {
        Node* victim = head;
        head = head->next;
        delete victim;
    } else {
        Node* prev = head;
        while (prev != nullptr && prev->next != nullptr) {
            if (prev->next->data == target) {
                Node* victim = prev->next;
                prev->next = victim->next;
                delete victim;
                break;
            }
            prev = prev->next;
        }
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
    solve147(head);
    clear(head);
    return 0;
}
```

## Program 148 — Remove all matching values

**Task:** Read a target. Remove every matching node, including consecutive matches.

**Think first:** Repeat head removal. After deleting a successor, stay at the same predecessor.

**Sample input:**
```text
6
4 4 7 4 9 4
4
```

**Expected output:**
```text
7 9
```

**Complexity:** O(n) worst-case operation time and O(1) auxiliary space, excluding the existing list. Building/printing/clearing the list also costs O(n).

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <unordered_map>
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

void solve148(Node*& head) {
    int target;
    if (!(cin >> target)) {
        cout << "Invalid input\n";
        return;
    }
    while (head != nullptr && head->data == target) {
        Node* victim = head;
        head = head->next;
        delete victim;
    }
    Node* cur = head;
    while (cur != nullptr && cur->next != nullptr) {
        if (cur->next->data == target) {
            Node* victim = cur->next;
            cur->next = victim->next;
            delete victim;
        } else {
            cur = cur->next;
        }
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
    solve148(head);
    clear(head);
    return 0;
}
```

## Program 149 — Frequency queries using hashing

**Task:** Read n integers, then q and q query values. Print the count of each query value in query order. n and q must be 0..100000.

**Think first:** Build frequency once; use find for queries so missing values do not insert entries.

**Sample input:**
```text
6
2 -1 2 5 -1 2
4
2 -1 9 5
```

**Expected output:**
```text
3 2 0 1
```

**Complexity:** Expected O(n + q) time; O(k + q) auxiliary space for k distinct values and q buffered answers. Worst-case collisions may degrade hash operations to linear time.

**Full working code:**

```cpp
#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

void solve149() {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) {
        cout << "Invalid input\n";
        return;
    }
    unordered_map<int, int> freq;
    for (int i = 0; i < n; ++i) {
        int x;
        if (!(cin >> x)) {
            cout << "Invalid input\n";
            return;
        }
        ++freq[x];
    }
    int q;
    if (!(cin >> q) || q < 0 || q > 100000) {
        cout << "Invalid input\n";
        return;
    }
    vector<int> answers;
    for (int i = 0; i < q; ++i) {
        int x;
        if (!(cin >> x)) {
            cout << "Invalid input\n";
            return;
        }
        auto it = freq.find(x);
        answers.push_back(it == freq.end() ? 0 : it->second);
    }
    for (size_t i = 0; i < answers.size(); ++i) {
        if (i != 0) cout << ' ';
        cout << answers[i];
    }
    cout << '\n';
}

int main() {
    solve149();
    return 0;
}
```
