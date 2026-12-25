#include <bits/stdc++.h>
#include <chrono>
using namespace std;
using ll = long long;
const ll INF = (1LL<<60);
int n;
vector<vector<ll>> d;
vector<bool> used;
vector<int> path, bestPath;
ll bestCost = INF;

ll mstCost(const vector<int>& nodes) {
    if (nodes.size() <= 1) return 0;
    vector<ll> key(nodes.size(), INF);
    vector<bool> in(nodes.size(), false);
    key[0] = 0;
    ll total = 0;
    for (size_t k = 0; k < nodes.size(); ++k) {
        int v = -1;
        for (size_t i = 0; i < nodes.size(); ++i)
            if (!in[i] && (v == -1 || key[i] < key[v])) v = (int)i;
        in[v] = true;
        total += key[v];
        for (size_t i = 0; i < nodes.size(); ++i)
            if (!in[i]) key[i] = min(key[i], d[nodes[v]][nodes[i]]);
    }
    return total;
}

ll lowerBound(int current, ll cost) {
    vector<int> rem;
    for (int i = 0; i < n; ++i) if (!used[i]) rem.push_back(i);
    if (rem.empty()) return cost + d[current][0];
    ll connectCurrent = INF, connectStart = INF;
    if (current == 0) {
        ll first = INF, second = INF;
        for (int v : rem) {
            ll x = d[0][v];
            if (x < first) { second = first; first = x; }
            else if (x < second) second = x;
        }
        connectCurrent = first; connectStart = second;
    } else {
        for (int v : rem) {
            connectCurrent = min(connectCurrent, d[current][v]);
            connectStart = min(connectStart, d[0][v]);
        }
    }
    return cost + mstCost(rem) + connectCurrent + connectStart;
}

void searchTSP(int current, ll cost) {
    if (cost >= bestCost) return;
    if ((int)path.size() == n) {
        ll total = cost + d[current][0];
        if (total < bestCost) { bestCost = total; bestPath = path; }
        return;
    }
    if (lowerBound(current, cost) >= bestCost) return;
    vector<pair<ll,int>> choices;
    for (int v = 1; v < n; ++v)
        if (!used[v]) choices.push_back({d[current][v], v});
    sort(choices.begin(), choices.end());
    for (auto [w,v] : choices) {
        used[v] = true; path.push_back(v);
        searchTSP(v, cost + w);
        path.pop_back(); used[v] = false;
    }
}

int main() {
    cout << "Enter number of cities: ";
    if (!(cin >> n) || n < 2 || n > 15) { cout << "Invalid number of cities (2 to 15).\n"; return 1; }
    d.assign(n, vector<ll>(n));
    cout << "Enter distance matrix:\n";
    for (int i=0;i<n;i++) for (int j=0;j<n;j++) cin >> d[i][j];
    cout << "Input distance matrix:\n";
    for (int i=0;i<n;i++) { for (int j=0;j<n;j++) cout << d[i][j] << " "; cout << "\n"; }
    for (int i=0;i<n;i++) if (d[i][i] != 0) { cout << "Invalid matrix: diagonal entries must be 0.\n"; return 1; }
    used.assign(n,false); used[0]=true; path={0};
    // Obtain an initial feasible upper bound using nearest neighbour.
    vector<bool> seen(n,false); seen[0]=true; vector<int> greedy={0}; ll greedyCost=0; int cur=0;
    for(int k=1;k<n;k++) { int pick=-1; for(int v=1;v<n;v++) if(!seen[v] && (pick==-1 || d[cur][v]<d[cur][pick])) pick=v; seen[pick]=true; greedyCost+=d[cur][pick]; cur=pick; greedy.push_back(cur); }
    greedyCost+=d[cur][0]; bestCost=greedyCost; bestPath=greedy;
    auto startTime = chrono::high_resolution_clock::now();
    searchTSP(0,0);
    auto endTime = chrono::high_resolution_clock::now();
    double elapsedMs = chrono::duration<double, milli>(endTime-startTime).count();
    cout << "\nOptimal tour: ";
    for(int v:bestPath) cout << char('A'+v) << " -> ";
    cout << "A\n";
    cout << "Minimum travel cost: " << bestCost << "\n";
    cout << "Algorithm: Branch and Bound\n";
    cout << fixed << setprecision(3) << "Execution time: " << elapsedMs << " ms\n";
    cout << "Process returned 0 (0x0)\n";
    return 0;
}
