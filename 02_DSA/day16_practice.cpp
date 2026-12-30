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
    int id;
    if (!(cin >> id) || id < 144 || id > 149) {
        cout << "Invalid input\n";
        return 0;
    }
    if (id == 149) {
        solve149();
        return 0;
    }
    Node* head = nullptr;
    if (!readList(head)) {
        cout << "Invalid input\n";
        clear(head);
        return 0;
    }
    switch (id) {
        case 144: solve144(head); break;
        case 145: solve145(head); break;
        case 146: solve146(head); break;
        case 147: solve147(head); break;
        case 148: solve148(head); break;
    }
    clear(head);
    return 0;
}
