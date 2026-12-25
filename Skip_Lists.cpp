#include <bits/stdc++.h>
using namespace std;

class SkipList {
    static const int MAX_LEVEL = 6;
    struct Node {
        int key;
        vector<Node*> next;
        Node(int value, int level) : key(value), next(level + 1, nullptr) {}
    };
    Node* head;
    int level;
    mt19937 rng{random_device{}()};

    int randomLevel() {
        int lvl = 0;
        while (lvl < MAX_LEVEL && (rng() % 2 == 0)) lvl++;
        return lvl;
    }

public:
    SkipList() : head(new Node(INT_MIN, MAX_LEVEL)), level(0) {}

    bool search(int key) const {
        Node* cur = head;
        for (int i = level; i >= 0; i--) {
            while (cur->next[i] && cur->next[i]->key < key)
                cur = cur->next[i];
        }
        cur = cur->next[0];
        return cur && cur->key == key;
    }

    void insert(int key) {
        vector<Node*> update(MAX_LEVEL + 1);
        Node* cur = head;
        for (int i = level; i >= 0; i--) {
            while (cur->next[i] && cur->next[i]->key < key)
                cur = cur->next[i];
            update[i] = cur;
        }
        cur = cur->next[0];
        if (cur && cur->key == key) {
            cout << "Duplicate key ignored.\n";
            return;
        }
        int newLevel = randomLevel();
        if (newLevel > level) {
            for (int i = level + 1; i <= newLevel; i++)
                update[i] = head;
            level = newLevel;
        }
        Node* node = new Node(key, newLevel);
        for (int i = 0; i <= newLevel; i++) {
            node->next[i] = update[i]->next[i];
            update[i]->next[i] = node;
        }
    }

    bool erase(int key) {
        vector<Node*> update(MAX_LEVEL + 1);
        Node* cur = head;
        for (int i = level; i >= 0; i--) {
            while (cur->next[i] && cur->next[i]->key < key)
                cur = cur->next[i];
            update[i] = cur;
        }
        cur = cur->next[0];
        if (!cur || cur->key != key) return false;
        for (int i = 0; i <= level; i++) {
            if (update[i]->next[i] != cur) break;
            update[i]->next[i] = cur->next[i];
        }
        delete cur;
        while (level > 0 && head->next[level] == nullptr) level--;
        return true;
    }

    void display() const {
        cout << "Level 0 (sorted): ";
        Node* cur = head->next[0];
        while (cur) { cout << cur->key << " "; cur = cur->next[0]; }
        cout << "\n";
    }

    ~SkipList() {
        Node* cur = head;
        while (cur) {
            Node* nextNode = cur->next[0];
            delete cur;
            cur = nextNode;
        }
    }
};

int main() {
    SkipList list;
    int q;
    cout << "Enter number of operations: ";
    if (!(cin >> q)) return 0;
    cout << "Operations: I x (insert), S x (search), D x (delete), P (print)\n";
    while (q--) {
        char op; cin >> op;
        if (op == 'I') {
            int x; cin >> x; list.insert(x);
        } else if (op == 'S') {
            int x; cin >> x;
            cout << (list.search(x) ? "Found\n" : "Not found\n");
        } else if (op == 'D') {
            int x; cin >> x;
            cout << (list.erase(x) ? "Deleted\n" : "Key not found\n");
        } else if (op == 'P') {
            list.display();
        } else {
            cout << "Unknown operation.\n";
        }
    }
    return 0;
}
