#include <iostream>
#include <vector>
#include <utility>
#include <algorithm>
#include <climits>
using namespace std;

class Graph {
public:
    int V;
    vector<vector<pair<int, long long>>> adj;

    Graph(int V) {
        this->V = V;
        adj.resize(V);
    }

    void addEdge(int u, int v, long long capacity) {
        adj[u].push_back({v, capacity});
        adj[v].push_back({u, capacity});
    }

    void widestFloydWarshall() {
        vector<vector<long long>> capacity(V, vector<long long>(V, 0));
        for (int i = 0; i < V; i++)
            capacity[i][i] = LLONG_MAX;

        for (int u = 0; u < V; u++) {
            for (auto edge : adj[u]) {
                int v = edge.first;
                long long value = edge.second;
                capacity[u][v] = max(capacity[u][v], value);
            }
        }

        for (int k = 0; k < V; k++) {
            for (int i = 0; i < V; i++) {
                for (int j = 0; j < V; j++) {
                    capacity[i][j] = max(
                        capacity[i][j],
                        min(capacity[i][k], capacity[k][j])
                    );
                }
            }
        }

        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (i == j)
                    cout << 0;
                else
                    cout << capacity[i][j];
                if (j + 1 < V)
                    cout << ' ';
            }
            cout << '\n';
        }
    }
};

int main() {
    int V, E;
    cin >> V >> E;
    Graph graph(V);
    for (int i = 0; i < E; i++) {
        int u, v;
        long long capacity;
        cin >> u >> v >> capacity;
        graph.addEdge(u, v, capacity);
    }
    graph.widestFloydWarshall();
    return 0;
}
