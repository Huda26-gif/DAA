#include <bits/stdc++.h>
using namespace std;

// Kahn's algorithm: topological ordering of a directed graph.
int main() {
    int V, E;
    cout << "Enter number of vertices and edges: ";
    if (!(cin >> V >> E)) return 0;
    vector<vector<int>> adj(V);
    vector<int> indegree(V, 0);
    cout << "Enter directed edges (u v), using vertices 0 to " << V-1 << ":\n";
    for (int i = 0; i < E; i++) {
        int u, v; cin >> u >> v;
        if (u < 0 || u >= V || v < 0 || v >= V) {
            cout << "Invalid vertex label.\n";
            return 0;
        }
        adj[u].push_back(v);
        indegree[v]++;
    }
    queue<int> q;
    for (int i = 0; i < V; i++)
        if (indegree[i] == 0) q.push(i);

    vector<int> order;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (int v : adj[u]) {
            indegree[v]--;
            if (indegree[v] == 0) q.push(v);
        }
    }
    if ((int)order.size() != V) {
        cout << "Cycle detected: topological ordering does not exist.\n";
    } else {
        cout << "Topological order: ";
        for (int v : order) cout << v << " ";
        cout << "\n";
    }
    return 0;
}
