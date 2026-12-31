# Day 17 — All Reference Programs (150–155)

Every program is standalone C++17. Read n (0..100000), then n int values, then any extra parameters. The combined runner reads a program ID first. Empty output lists print a blank line. Invalid input prints Invalid input. Attempt programs 150–152 first; 153–155 are extensions after the foundation gate.

## Program 150 — Reverse a singly linked list

**Problem:** Read n and n integers. Reverse links, rather than copying values into an array.

**Think first:** Save next before reversing each arrow.

**Sample input:**
```text
4
10 20 30 40
```

**Expected output:**
```text
40 30 20 10
```

**Complexity (operation, excluding list construction and output):** O(n) time; O(1) auxiliary space.

**Full working code:**

```cpp
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    explicit Node(int value) : data(value), next(nullptr) {}
};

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

void clear(Node*& head) {
    // Requires an acyclic list.
    while (head != nullptr) {
        Node* victim = head;
        head = head->next;
        delete victim;
    }
}

void printList(const Node* head) {
    for (const Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur != head) cout << ' ';
        cout << cur->data;
    }
    cout << '\n';
}

Node* reverseList(Node* head) {
    Node* prev = nullptr;
    Node* cur = head;
    while (cur != nullptr) {
        Node* next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    return prev;
}
void solve150(Node*& head) {
    head = reverseList(head);
    printList(head);
}

int main() {
    Node* head = nullptr;
    if (!readList(head)) {
        cout << "Invalid input\n";
        clear(head);
        return 0;
    }
    solve150(head);
    clear(head);
    return 0;
}
```

## Program 151 — Find the middle node

**Problem:** Print the middle value; for even length use the second middle. Empty list: print Empty.

**Think first:** Slow advances one, fast advances two. Stop when fast or fast->next is null.

**Sample input:**
```text
4
10 20 30 40
```

**Expected output:**
```text
30
```

**Complexity (operation, excluding list construction and output):** O(n) time; O(1) auxiliary space.

**Full working code:**

```cpp
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    explicit Node(int value) : data(value), next(nullptr) {}
};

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

void clear(Node*& head) {
    // Requires an acyclic list.
    while (head != nullptr) {
        Node* victim = head;
        head = head->next;
        delete victim;
    }
}

void printList(const Node* head) {
    for (const Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur != head) cout << ' ';
        cout << cur->data;
    }
    cout << '\n';
}


void solve151(Node*& head) {
    Node* slow = head;
    Node* fast = head;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }
    if (slow == nullptr) cout << "Empty\n";
    else cout << slow->data << '\n';
}

int main() {
    Node* head = nullptr;
    if (!readList(head)) {
        cout << "Invalid input\n";
        clear(head);
        return 0;
    }
    solve151(head);
    clear(head);
    return 0;
}
```

## Program 152 — Find kth node from the end

**Problem:** Read k after the list. k is one-based; k=1 means the tail. Print Invalid input for k outside 1..n.

**Think first:** Advance lead by k steps, then advance both pointers until lead reaches null.

**Sample input:**
```text
5
10 20 30 40 50
2
```

**Expected output:**
```text
40
```

**Complexity (operation, excluding list construction and output):** O(n) time; O(1) auxiliary space.

**Full working code:**

```cpp
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    explicit Node(int value) : data(value), next(nullptr) {}
};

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

void clear(Node*& head) {
    // Requires an acyclic list.
    while (head != nullptr) {
        Node* victim = head;
        head = head->next;
        delete victim;
    }
}

void printList(const Node* head) {
    for (const Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur != head) cout << ' ';
        cout << cur->data;
    }
    cout << '\n';
}


void solve152(Node*& head) {
    int k;
    if (!(cin >> k) || k <= 0) {
        cout << "Invalid input\n";
        return;
    }
    Node* lead = head;
    for (int i = 0; i < k; ++i) {
        if (lead == nullptr) {
            cout << "Invalid input\n";
            return;
        }
        lead = lead->next;
    }
    Node* follow = head;
    while (lead != nullptr) {
        lead = lead->next;
        follow = follow->next;
    }
    cout << follow->data << '\n';
}

int main() {
    Node* head = nullptr;
    if (!readList(head)) {
        cout << "Invalid input\n";
        clear(head);
        return 0;
    }
    solve152(head);
    clear(head);
    return 0;
}
```

## Program 153 — Detect a cycle using Floyd’s algorithm

**Problem:** Read pos after n values; -1 means no cycle, otherwise pos is the zero-based node index reached by the tail. Print YES or NO.

**Think first:** Compare pointer identity, not node values. Break the test-created cycle before cleanup.

**Sample input:**
```text
4
3 2 0 -4
1
```

**Expected output:**
```text
YES
```

**Complexity (operation, excluding list construction and output):** O(n) time; O(1) auxiliary space.

**Full working code:**

```cpp
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    explicit Node(int value) : data(value), next(nullptr) {}
};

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

void clear(Node*& head) {
    // Requires an acyclic list.
    while (head != nullptr) {
        Node* victim = head;
        head = head->next;
        delete victim;
    }
}

void printList(const Node* head) {
    for (const Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur != head) cout << ' ';
        cout << cur->data;
    }
    cout << '\n';
}

// Returns a meeting node inside the cycle, or nullptr.
Node* meetingPoint(Node* head) {
    Node* slow = head;
    Node* fast = head;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return slow;
    }
    return nullptr;
}

// Create a cycle only for the exercise. pos = -1 means no cycle.
// Return the tail so the original acyclic list can be restored.
bool makeCycle(Node* head, int pos, Node*& tail) {
    tail = nullptr;
    if (pos < -1) return false;
    Node* entry = nullptr;
    int index = 0;
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        if (index == pos) entry = cur;
        tail = cur;
        ++index;
    }
    if (pos == -1) return true;
    if (entry == nullptr || tail == nullptr) return false;
    tail->next = entry;
    return true;
}
void solve153(Node*& head) {
    int pos;
    Node* tail = nullptr;
    if (!(cin >> pos) || !makeCycle(head, pos, tail)) {
        cout << "Invalid input\n";
        return;
    }
    bool hasCycle = meetingPoint(head) != nullptr;
    if (tail != nullptr) tail->next = nullptr;
    cout << (hasCycle ? "YES" : "NO") << '\n';
}

int main() {
    Node* head = nullptr;
    if (!readList(head)) {
        cout << "Invalid input\n";
        clear(head);
        return 0;
    }
    solve153(head);
    clear(head);
    return 0;
}
```

## Program 154 — Find the cycle entry index

**Problem:** Use the same pos convention as program 153. Print the actual cycle entry index, or -1 if there is no cycle.

**Think first:** After a meeting, reset one pointer to head; advance both one step until equal.

**Sample input:**
```text
5
7 7 2 9 1
2
```

**Expected output:**
```text
2
```

**Complexity (operation, excluding list construction and output):** O(n) time; O(1) auxiliary space.

**Full working code:**

```cpp
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    explicit Node(int value) : data(value), next(nullptr) {}
};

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

void clear(Node*& head) {
    // Requires an acyclic list.
    while (head != nullptr) {
        Node* victim = head;
        head = head->next;
        delete victim;
    }
}

void printList(const Node* head) {
    for (const Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur != head) cout << ' ';
        cout << cur->data;
    }
    cout << '\n';
}

// Returns a meeting node inside the cycle, or nullptr.
Node* meetingPoint(Node* head) {
    Node* slow = head;
    Node* fast = head;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return slow;
    }
    return nullptr;
}

// Create a cycle only for the exercise. pos = -1 means no cycle.
// Return the tail so the original acyclic list can be restored.
bool makeCycle(Node* head, int pos, Node*& tail) {
    tail = nullptr;
    if (pos < -1) return false;
    Node* entry = nullptr;
    int index = 0;
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        if (index == pos) entry = cur;
        tail = cur;
        ++index;
    }
    if (pos == -1) return true;
    if (entry == nullptr || tail == nullptr) return false;
    tail->next = entry;
    return true;
}
void solve154(Node*& head) {
    int pos;
    Node* tail = nullptr;
    if (!(cin >> pos) || !makeCycle(head, pos, tail)) {
        cout << "Invalid input\n";
        return;
    }
    Node* met = meetingPoint(head);
    int index = -1;
    if (met != nullptr) {
        Node* fromHead = head;
        while (fromHead != met) {
            fromHead = fromHead->next;
            met = met->next;
        }
        index = 0;
        for (Node* cur = head; cur != fromHead; cur = cur->next)
            ++index;
    }
    if (tail != nullptr) tail->next = nullptr;
    cout << index << '\n';
}

int main() {
    Node* head = nullptr;
    if (!readList(head)) {
        cout << "Invalid input\n";
        clear(head);
        return 0;
    }
    solve154(head);
    clear(head);
    return 0;
}
```

## Program 155 — Check if a linked list is a palindrome

**Problem:** Print YES or NO, then print the original list to demonstrate that its links were restored. Empty list is considered a palindrome.

**Think first:** Find the end of the first half, reverse the second half, compare, and restore it even on mismatch.

**Sample input:**
```text
5
1 2 3 2 1
```

**Expected output:**
```text
YES
1 2 3 2 1
```

**Complexity (operation, excluding list construction and output):** O(n) time; O(1) auxiliary space.

**Full working code:**

```cpp
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    explicit Node(int value) : data(value), next(nullptr) {}
};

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

void clear(Node*& head) {
    // Requires an acyclic list.
    while (head != nullptr) {
        Node* victim = head;
        head = head->next;
        delete victim;
    }
}

void printList(const Node* head) {
    for (const Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur != head) cout << ' ';
        cout << cur->data;
    }
    cout << '\n';
}

Node* reverseList(Node* head) {
    Node* prev = nullptr;
    Node* cur = head;
    while (cur != nullptr) {
        Node* next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    return prev;
}
bool isPalindrome(Node* head) {
    if (head == nullptr || head->next == nullptr) return true;
    Node* slow = head;
    Node* fast = head;
    while (fast->next != nullptr && fast->next->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }
    Node* second = reverseList(slow->next);
    slow->next = second;
    bool same = true;
    Node* left = head;
    Node* right = second;
    while (right != nullptr) {
        if (left->data != right->data) same = false;
        left = left->next;
        right = right->next;
    }
    slow->next = reverseList(second);
    return same;
}

void solve155(Node*& head) {
    cout << (isPalindrome(head) ? "YES" : "NO") << '\n';
    printList(head);
}

int main() {
    Node* head = nullptr;
    if (!readList(head)) {
        cout << "Invalid input\n";
        clear(head);
        return 0;
    }
    solve155(head);
    clear(head);
    return 0;
}
```
