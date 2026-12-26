#include <iostream>
#include <vector>
#include <queue>
using namespace std;

// Graph ADT for topological sorting using Kahn's algorithm.
class DirectedGraph {
private:
    int vertices;
    vector<vector<int>> adjacencyList;

public:
    // Create a graph with the given number of vertices.
    explicit DirectedGraph(int vertexCount)
        : vertices(vertexCount), adjacencyList(vertexCount) {}

    // Insert a directed edge u -> v.
    bool addEdge(int u, int v) {
        if (u < 0 || u >= vertices || v < 0 || v >= vertices)
            return false;

        adjacencyList[u].push_back(v);
        return true;
    }

    // Generate a topological ordering.
    // Returns false when the graph contains a directed cycle.
    bool topologicalSort(vector<int>& order) const {
        vector<int> indegree(vertices, 0);

        for (int u = 0; u < vertices; ++u)
            for (int v : adjacencyList[u])
                ++indegree[v];

        queue<int> ready;
        for (int i = 0; i < vertices; ++i)
            if (indegree[i] == 0)
                ready.push(i);

                      order.clear();

        while (!ready.empty()) {
            int u = ready.front();
            ready.pop();
            order.push_back(u);

            for (int v : adjacencyList[u]) {
                --indegree[v];
                if (indegree[v] == 0)
                    ready.push(v);
            }
        }

        return static_cast<int>(order.size()) == vertices;
    }

    int getVertexCount() const {
        return vertices;
    }
};
int main() {
    int V, E;
    cout << "Enter number of vertices and edges: ";
    if (!(cin >> V >> E)) return 0;

    if (V < 0 || E < 0) {
        cout << "Invalid graph size. V and E must be non-negative.\n";
        return 0;
    }

    DirectedGraph graph(V);
    cout << "Enter directed edges (u v), using vertices 0 to " << V - 1 << ":\n";

    for (int i = 0; i < E; ++i) {
        int u, v;
        if (!(cin >> u >> v)) {
            cout << "Invalid edge input.\n";
            return 0;
        }
        if (!graph.addEdge(u, v)) {
            cout << "Invalid vertex label.\n";
            return 0;
        }
    }

    vector<int> order;
    if (!graph.topologicalSort(order)) {
        cout << "Cycle detected: topological ordering does not exist.\n";
    } else {
        cout << "Topological order: ";
        for (int vertex : order) cout << vertex << " ";
        cout << "\n";
    }

    return 0;
}

        order.clear();
