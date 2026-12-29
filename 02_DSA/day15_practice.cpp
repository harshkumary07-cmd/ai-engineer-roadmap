// Day 15: enter program ID, n, n values, then extra input if requested.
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

// Program 138: Build and traverse a singly linked list
namespace program138 {
void solve(Node*& head) {
    printList(head);
}
}

// Program 139: Count nodes
namespace program139 {
void solve(Node*& head) {
    int count = 0;
    for (const Node* cur = head; cur != nullptr; cur = cur->next)
        ++count;
    cout << count << '\n';
}
}

// Program 140: Search a linked list
namespace program140 {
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
}

// Program 141: Insert at the front
namespace program141 {
void solve(Node*& head) {
    int value;
    if (!(cin >> value)) { cout << "Invalid input\n"; return; }
    Node* node = new Node(value);
    node->next = head;
    head = node;
    printList(head);
}
}

// Program 142: Insert at the end
namespace program142 {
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
}

// Program 143: Delete the first node
namespace program143 {
void solve(Node*& head) {
    if (head == nullptr) { cout << "EMPTY\n"; return; }
    Node* old = head;
    head = head->next;
    delete old;
    printList(head);
}
}

int main() {
    int id;
    if (!(cin >> id)) return 0;
    if (id < 138 || id > 143) { cout << "Invalid program ID\n"; return 0; }
    Node* head = nullptr;
    if (!readList(head)) {
        cout << "Invalid input\n";
        clear(head);
        return 0;
    }
    switch (id) {
        case 138: program138::solve(head); break;
        case 139: program139::solve(head); break;
        case 140: program140::solve(head); break;
        case 141: program141::solve(head); break;
        case 142: program142::solve(head); break;
        case 143: program143::solve(head); break;
    }
    clear(head);
    return 0;
}
