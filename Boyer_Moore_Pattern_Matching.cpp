#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>
using namespace std;

// Build the bad-character shift table.
void buildBadCharacterTable(const string& pattern, vector<int>& badChar) {
    const int ALPHABET_SIZE = 256;
    badChar.assign(ALPHABET_SIZE, -1);

    for (int i = 0; i < (int)pattern.size(); ++i) {
        badChar[(unsigned char)pattern[i]] = i;
    }
}

// Preprocess the pattern to build the strong good-suffix shift table.
void buildGoodSuffixTable(const string& pattern,
                          vector<int>& shift,
                          vector<int>& borderPosition) {
    int m = (int)pattern.size();

    shift.assign(m + 1, 0);
    borderPosition.assign(m + 1, 0);

    int i = m;
    int j = m + 1;
    borderPosition[i] = j;

    while (i > 0) {
        while (j <= m && pattern[i - 1] != pattern[j - 1]) {
            if (shift[j] == 0) {
                shift[j] = j - i;
            }
            j = borderPosition[j];
        }
        --i;
        --j;
        borderPosition[i] = j;
    }

    j = borderPosition[0];
    for (i = 0; i <= m; ++i) {
        if (shift[i] == 0) {
            shift[i] = j;
        }
        if (i == j) {
            j = borderPosition[j];
        }
    }
}

// Boyer-Moore search using both heuristics.
// Returns all starting indices where the pattern occurs (0-based).
vector<int> boyerMooreSearch(const string& text, const string& pattern,
                             long long& comparisons) {
    vector<int> matches;
    comparisons = 0;

    if (pattern.empty() || text.empty() || pattern.size() > text.size()) {
        return matches;
    }

    const int n = (int)text.size();
    const int m = (int)pattern.size();

    vector<int> badChar;
    vector<int> shift, borderPosition;

    buildBadCharacterTable(pattern, badChar);
    buildGoodSuffixTable(pattern, shift, borderPosition);

    int alignment = 0;

    while (alignment <= n - m) {
        int j = m - 1;

        // Compare pattern and text from right to left.
        while (j >= 0) {
            ++comparisons;
            if (pattern[j] != text[alignment + j]) {
                break;
            }
            --j;
        }

        if (j < 0) {
            matches.push_back(alignment);

            // Shift after a complete match. This also finds overlapping matches.
            alignment += shift[0];
        } else {
            int badCharacterShift =
                j - badChar[(unsigned char)text[alignment + j]];
            int goodSuffixShift = shift[j + 1];

            alignment += max(1, max(badCharacterShift, goodSuffixShift));
        }
    }

    return matches;
}

int main() {
    cout << "============================================\n";
    cout << "       BOYER-MOORE PATTERN MATCHING\n";
    cout << "============================================\n\n";

    int testCases;
    cout << "Enter number of test cases: ";
    cin >> testCases;

    if (!cin || testCases <= 0) {
        cerr << "Invalid number of test cases.\n";
        return 1;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int tc = 1; tc <= testCases; ++tc) {
        string text, pattern;

        cout << "\n--- Test Case " << tc << " ---\n";
        cout << "Enter text: ";
        getline(cin, text);

        cout << "Enter pattern: ";
        getline(cin, pattern);

        if (pattern.empty()) {
            cout << "Pattern must not be empty.\n";
            continue;
        }

        long long comparisons = 0;
        vector<int> positions = boyerMooreSearch(text, pattern, comparisons);

        cout << "\nText: " << text << '\n';
        cout << "Pattern: " << pattern << '\n';

        if (positions.empty()) {
            cout << "Pattern not found.\n";
        } else {
            cout << "Pattern found at index/indices (0-based): ";
            for (int i = 0; i < (int)positions.size(); ++i) {
                if (i > 0) cout << ", ";
                cout << positions[i];
            }
            cout << '\n';
            cout << "Total occurrences: " << positions.size() << '\n';
        }

        cout << "Character comparisons: " << comparisons << '\n';
    }

    cout << "\n============================================\n";
    cout << "             EXECUTION COMPLETED\n";
    cout << "============================================\n";

    return 0;
}
