#include <bits/stdc++.h>
#include <chrono>
using namespace std;

class BranchAndBoundTSP {
private:
    using ll = long long;
    static constexpr ll INF = (1LL << 60);

    int n;
    vector<vector<ll>> distance;
    vector<bool> visited;
    vector<int> currentPath, bestPath;
    ll bestCost = INF;

    // Prim's algorithm computes an MST cost over the unvisited cities.
    ll mstCost(const vector<int>& nodes) const {
        if (nodes.size() <= 1) return 0;

        vector<ll> key(nodes.size(), INF);
        vector<bool> inTree(nodes.size(), false);
        key[0] = 0;
        ll total = 0;

        for (size_t count = 0; count < nodes.size(); ++count) {
            int v = -1;
            for (size_t i = 0; i < nodes.size(); ++i) {
                if (!inTree[i] && (v == -1 || key[i] < key[v]))
                    v = static_cast<int>(i);
            }
            inTree[v] = true;
            total += key[v];

            for (size_t i = 0; i < nodes.size(); ++i) {
                if (!inTree[i])
                    key[i] = min(key[i], distance[nodes[v]][nodes[i]]);
            }
        }
        return total;
    }

    // Lower bound = current cost + MST(remaining) + two connecting edges.
    ll lowerBound(int current, ll cost) const {
        vector<int> remaining;
        for (int i = 0; i < n; ++i)
            if (!visited[i]) remaining.push_back(i);

        if (remaining.empty()) return cost + distance[current][0];

        ll connectCurrent = INF, connectStart = INF;
        if (current == 0) {
            ll first = INF, second = INF;
            for (int v : remaining) {
                ll edge = distance[0][v];
                if (edge < first) {
                    second = first;
                    first = edge;
                } else if (edge < second) {
                    second = edge;
                }
            }
            connectCurrent = first;
            connectStart = (second == INF ? first : second);
        } else {
            for (int v : remaining) {
                connectCurrent = min(connectCurrent, distance[current][v]);
                connectStart = min(connectStart, distance[0][v]);
            }
        }
        return cost + mstCost(remaining) + connectCurrent + connectStart;
    }

    void search(int current, ll cost) {
        if (cost >= bestCost) return;

        if (static_cast<int>(currentPath.size()) == n) {
            ll total = cost + distance[current][0];
            if (total < bestCost) {
                bestCost = total;
                bestPath = currentPath;
            }
            return;
        }

        if (lowerBound(current, cost) >= bestCost) return;

        vector<pair<ll, int>> choices;
        for (int v = 1; v < n; ++v)
            if (!visited[v]) choices.push_back({distance[current][v], v});
        sort(choices.begin(), choices.end());

        for (const auto& [edgeCost, next] : choices) {
            visited[next] = true;
            currentPath.push_back(next);
            search(next, cost + edgeCost);
            currentPath.pop_back();
            visited[next] = false;
        }
    }

    // Nearest-neighbour tour supplies an initial feasible upper bound.
    void initializeUpperBound() {
        vector<bool> seen(n, false);
        vector<int> greedyPath{0};
        seen[0] = true;
        ll greedyCost = 0;
        int current = 0;

        for (int step = 1; step < n; ++step) {
            int pick = -1;
            for (int v = 1; v < n; ++v) {
                if (!seen[v] &&
                    (pick == -1 || distance[current][v] < distance[current][pick]))
                    pick = v;
            }
            seen[pick] = true;
            greedyCost += distance[current][pick];
            current = pick;
            greedyPath.push_back(current);
        }
        greedyCost += distance[current][0];
        bestCost = greedyCost;
        bestPath = greedyPath;
    }

public:
    explicit BranchAndBoundTSP(const vector<vector<long long>>& matrix)
        : n(static_cast<int>(matrix.size())), distance(matrix) {}

    bool isValid() const {
        if (n < 2 || n > 15) return false;
        for (int i = 0; i < n; ++i) {
            if (static_cast<int>(distance[i].size()) != n || distance[i][i] != 0)
                return false;
            for (int j = 0; j < n; ++j) {
                if (distance[i][j] < 0 || distance[i][j] != distance[j][i])
                    return false;
            }
        }
        return true;
    }

    // Public ADT operation: solve and return whether a tour was produced.
    bool solve() {
        if (!isValid()) return false;
        visited.assign(n, false);
        visited[0] = true;
        currentPath = {0};
        initializeUpperBound();
        search(0, 0);
        return !bestPath.empty();
    }

    long long getMinimumCost() const { return bestCost; }
    const vector<int>& getOptimalTour() const { return bestPath; }
    int getCityCount() const { return n; }
};

int main() {
    cout << "============================================\n";
    cout << "       TSP - BRANCH AND BOUND (ADT)\n";
    cout << "============================================\n";
    int n;
    cout << "Enter number of cities: ";
    if (!(cin >> n)) return 0;
    if (n < 2 || n > 15) {
        cout << "Invalid number of cities (2 to 15).\n";
        return 1;
    }

    vector<vector<long long>> matrix(n, vector<long long>(n));
    cout << "Enter distance matrix:\n";
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            if (!(cin >> matrix[i][j])) {
                cout << "Invalid matrix input.\n";
                return 1;
            }

    cout << "Input distance matrix:\n";
    for (const auto& row : matrix) {
        for (long long value : row) cout << value << " ";
        cout << "\n";
    }

    BranchAndBoundTSP solver(matrix);
    if (!solver.isValid()) {
        cout << "Invalid matrix: require non-negative symmetric distances and zero diagonal.\n";
        return 1;
    }

    auto startTime = chrono::high_resolution_clock::now();
    bool solved = solver.solve();
    auto endTime = chrono::high_resolution_clock::now();
    if (!solved) {
        cout << "No tour found.\n";
        return 1;
    }

    cout << "\nOptimal tour: ";
    for (int city : solver.getOptimalTour())
        cout << char('A' + city) << " -> ";
    cout << "A\n";
    cout << "Minimum travel cost: " << solver.getMinimumCost() << "\n";
    cout << "Algorithm: Branch and Bound\n";
    cout << fixed << setprecision(3)
         << "Execution time: "
         << chrono::duration<double, milli>(endTime - startTime).count()
         << " ms\n";
    cout << "Process returned 0 (0x0)\n";
    return 0;
}
