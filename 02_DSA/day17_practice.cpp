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

void solve150(Node*& head) {
    head = reverseList(head);
    printList(head);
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
    int id;
    if (!(cin >> id) || id < 150 || id > 155) {
        cout << "Invalid input\n";
        return 0;
    }
    Node* head = nullptr;
    if (!readList(head)) {
        cout << "Invalid input\n";
        clear(head);
        return 0;
    }
    switch (id) {
        case 150: solve150(head); break;
        case 151: solve151(head); break;
        case 152: solve152(head); break;
        case 153: solve153(head); break;
        case 154: solve154(head); break;
        case 155: solve155(head); break;
    }
    clear(head);
    return 0;
}
