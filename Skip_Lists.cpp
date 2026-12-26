#include <bits/stdc++.h>
using namespace std;

// SkipList ADT: encapsulates randomized ordered-set operations.
class SkipList {
private:
    static constexpr int MAX_LEVEL = 6;

    struct Node {
        int key;
        vector<Node*> next;
        Node(int value, int nodeLevel) : key(value), next(nodeLevel + 1, nullptr) {}
    };

    Node* head;
    int currentLevel;
    mt19937 rng;

    // Private helper: choose a level with promotion probability approximately 1/2.
    int randomLevel() {
        int nodeLevel = 0;
        while (nodeLevel < MAX_LEVEL && (rng() % 2 == 0)) ++nodeLevel;
        return nodeLevel;
    }

    // Private helper: locate predecessors of key at each active level.
    void findPredecessors(int key, vector<Node*>& update) const {
        Node* current = head;
        for (int i = currentLevel; i >= 0; --i) {
            while (current->next[i] && current->next[i]->key < key)
                current = current->next[i];
            update[i] = current;
        }
    }

public:
    // Constructor initializes an empty skip list.
    SkipList() : head(new Node(INT_MIN, MAX_LEVEL)), currentLevel(0), rng(random_device{}()) {}

    // Prevent unsafe shallow copies of owned nodes.
SkipList(const SkipList&) = delete;
    SkipList& operator=(const SkipList&) = delete;

    // Public operation: search for a key.
    bool search(int key) const {
        Node* current = head;
        for (int i = currentLevel; i >= 0; --i) {
            while (current->next[i] && current->next[i]->key < key)
                current = current->next[i];
        }
        current = current->next[0];
        return current && current->key == key;
    }

    // Public operation: insert a key; duplicate keys are ignored.
    bool insert(int key) {
        vector<Node*> update(MAX_LEVEL + 1, nullptr);
        findPredecessors(key, update);
        Node* current = update[0]->next[0];
        if (current && current->key == key) return false;

        int nodeLevel = randomLevel();
        if (nodeLevel > currentLevel) {
            for (int i = currentLevel + 1; i <= nodeLevel; ++i) update[i] = head;
            currentLevel = nodeLevel;
        }

        Node* node = new Node(key, nodeLevel);
        for (int i = 0; i <= nodeLevel; ++i) {
            node->next[i] = update[i]->next[i];
            update[i]->next[i] = node;
        }
        return true;
    }

    // Public operation: delete a key; return false if it does not exist.
    bool erase(int key) {
        vector<Node*> update(MAX_LEVEL + 1, nullptr);
        findPredecessors(key, update);
        Node* target = update[0]->next[0];
        if (!target || target->key != key) return false;

        for (int i = 0; i <= currentLevel; ++i) {
            if (update[i]->next[i] != target) break;
            update[i]->next[i] = target->next[i];
        }
        delete target;
        while (currentLevel > 0 && head->next[currentLevel] == nullptr) --currentLevel;
        return true;
    }

    // Public operation: display keys in ascending order.
    void display() const {
        cout << "Level 0 (sorted): ";
        Node* current = head->next[0];
        while (current) {
            cout << current->key << ' ';
            current = current->next[0];
        }
        cout << '\n';
    }

    // Destructor releases every node exactly once via level zero.
    ~SkipList() {
        Node* current = head;
        while (current) {
            Node* nextNode = current->next[0];
            delete current;
            current = nextNode;
        }
    }
};

int main() {
    SkipList list;
    int q;
    cout << "Enter number of operations: ";
    if (!(cin >> q) || q < 0) return 0;
    cout << "Operations: I x (insert), S x (search), D x (delete), P (print)\n";

    while (q--) {
        char operation;
        if (!(cin >> operation)) break;
        if (operation == 'I') {
            int key; cin >> key;
            cout << (list.insert(key) ? "Inserted\n" : "Duplicate key ignored.\n");
        } else if (operation == 'S') {
            int key; cin >> key;
            cout << (list.search(key) ? "Found\n" : "Not found\n");
        } else if (operation == 'D') {
            int key; cin >> key;
            cout << (list.erase(key) ? "Deleted\n" : "Key not found\n");
        } else if (operation == 'P') {
            list.display();
        } else {
            cout << "Unknown operation.\n";
        }
    }
    return 0;
}
