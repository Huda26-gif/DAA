#include <iostream>
#include <vector>
using namespace std;

// Abstract Data Type for generating k-element combinations.
class CombinationGenerator {
private:
    int n, k;
    vector<int> current;
    long long count;

    // Private recursive helper: backtracking with pruning.
    void generate(int start) {
        if ((int)current.size() == k) {
            count++;
            cout << "{ ";
            for (int x : current) cout << x << " ";
            cout << "}\n";
            return;
        }

        int need = k - (int)current.size();
        for (int x = start; x <= n - need + 1; x++) {
            current.push_back(x);
            generate(x + 1);
            current.pop_back();
        }
    }
public:
    // Constructor initializes the ADT.
    CombinationGenerator(int total, int choose)
        : n(total), k(choose), count(0) {}

    // Validate the input values.
    bool isValid() const {
        return n >= 0 && k >= 0 && k <= n;
    }

    // Public operation to generate and display all combinations.
    void generateAll() {
        current.clear();
        count = 0;
        cout << "Combinations:\n";
        generate(1);
        cout << "Total combinations: " << count << "\n";
    }

    // Return the number of generated combinations.
    long long getCount() const {
        return count;
    }
};

int main() {
    int n, k;
    cout << "Enter n and k: ";
    if (!(cin >> n >> k)) return 0;

    CombinationGenerator generator(n, k);
    if (!generator.isValid()) {
        cout << "Invalid input: require 0 <= k <= n.\n";
        return 0;
    }

    generator.generateAll();
    return 0;
}
