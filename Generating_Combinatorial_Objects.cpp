#include <bits/stdc++.h>
using namespace std;

// Generate all k-element combinations chosen from 1..n.
void generateCombinations(int n, int k, int start,
                          vector<int>& current, long long& count) {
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
        generateCombinations(n, k, x + 1, current, count);
        current.pop_back();
    }
}

int main() {
    int n, k;
    cout << "Enter n and k: ";
    if (!(cin >> n >> k)) return 0;
    if (n < 0 || k < 0 || k > n) {
        cout << "Invalid input: require 0 <= k <= n.\n";
        return 0;
    }
    vector<int> current;
    long long count = 0;
    cout << "Combinations:\n";
    generateCombinations(n, k, 1, current, count);
    cout << "Total combinations: " << count << "\n";
    return 0;
}
