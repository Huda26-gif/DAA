#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>
using namespace std;

// Boyer-Moore Pattern Matcher ADT.
class BoyerMooreMatcher {
private:
    static const int ALPHABET_SIZE = 256;

    // Private preprocessing operation: bad-character table.
    void buildBadCharacterTable(const string& pattern, vector<int>& badChar) const {
        badChar.assign(ALPHABET_SIZE, -1);
        for (int i = 0; i < (int)pattern.size(); ++i)
            badChar[(unsigned char)pattern[i]] = i;
    }

    // Private preprocessing operation: strong good-suffix table.
    void buildGoodSuffixTable(const string& pattern, vector<int>& shift,
                              vector<int>& borderPosition) const {
        int m = (int)pattern.size();
        shift.assign(m + 1, 0);
        borderPosition.assign(m + 1, 0);
        int i = m, j = m + 1;
        borderPosition[i] = j;

        while (i > 0) {
            while (j <= m && pattern[i - 1] != pattern[j - 1]) {
                if (shift[j] == 0) shift[j] = j - i;
                j = borderPosition[j];
            }
            --i;
            --j;
            borderPosition[i] = j;
        }

        j = borderPosition[0];
        for (i = 0; i <= m; ++i) {
            if (shift[i] == 0) shift[i] = j;
            if (i == j) j = borderPosition[j];
        }
    }

public:
    struct SearchResult {
        vector<int> positions;
        long long comparisons = 0;
    };

    // Public operation: find all (including overlapping) pattern occurrences.
    SearchResult search(const string& text, const string& pattern) const {
        SearchResult result;
        if (pattern.empty() || text.empty() || pattern.size() > text.size())
            return result;

        const int n = (int)text.size();
        const int m = (int)pattern.size();
        vector<int> badChar, shift, borderPosition;
        buildBadCharacterTable(pattern, badChar);
        buildGoodSuffixTable(pattern, shift, borderPosition);

        int alignment = 0;
        while (alignment <= n - m) {
            int j = m - 1;
            while (j >= 0) {
                ++result.comparisons;
                if (pattern[j] != text[alignment + j]) break;
                --j;
            }

            if (j < 0) {
                result.positions.push_back(alignment);
                alignment += shift[0];
            } else {
                int badShift = j - badChar[(unsigned char)text[alignment + j]];
                int goodShift = shift[j + 1];
                alignment += max(1, max(badShift, goodShift));
            }
        }
        return result;
    }
};

int main() {
    cout << "============================================\n";
    cout << "       BOYER-MOORE PATTERN MATCHING (ADT)\n";
    cout << "============================================\n\n";

    int testCases;
    cout << "Enter number of test cases: ";
    cin >> testCases;
    if (!cin || testCases <= 0) {
        cerr << "Invalid number of test cases.\n";
        return 1;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    BoyerMooreMatcher matcher;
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

        BoyerMooreMatcher::SearchResult result = matcher.search(text, pattern);
        cout << "\nText: " << text << '\n';
        cout << "Pattern: " << pattern << '\n';
        if (result.positions.empty()) {
            cout << "Pattern not found.\n";
        } else {
            cout << "Pattern found at index/indices (0-based): ";
            for (int i = 0; i < (int)result.positions.size(); ++i) {
                if (i) cout << ", ";
                cout << result.positions[i];
            }
            cout << '\n' << "Total occurrences: " << result.positions.size() << '\n';
        }
        cout << "Character comparisons: " << result.comparisons << '\n';
    }

    cout << "\n============================================\n";
    cout << "             EXECUTION COMPLETED\n";
    cout << "============================================\n";
    return 0;
}
