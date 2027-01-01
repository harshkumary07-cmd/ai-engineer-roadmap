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

class STLStack {
    stack<int> data;
public:
    explicit STLStack(int /*capacity*/) {}
    int size() const { return static_cast<int>(data.size()); }
    void push(int value) { data.push(value); }
    int top() const { return data.top(); }
    void pop() { data.pop(); }
};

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
    int id;
    if (!(cin >> id)) {
        cout << "Invalid input\n";
        return 0;
    }
    switch (id) {
        case 156: runCommands<ArrayStack>(); break;
        case 157: runCommands<LinkedStack>(); break;
        case 158: runCommands<STLStack>(); break;
        case 159:
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            solve159();
            break;
        case 160:
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            solve160();
            break;
        case 161: runCommands<MinStack, true>(); break;
        default: cout << "Invalid input\n";
    }
    return 0;
}
