#include <iostream>
#include <vector>
#include <utility>
#include <algorithm>
#include <climits>
using namespace std;

class Graph {
public:
    int V;
    const long long INF = LLONG_MAX / 4;
    vector<vector<pair<int, long long>>> adj;

    Graph(int V) {
        this->V = V;
        adj.resize(V);
    }

    void addEdge(int u, int v, long long wt) {
        adj[u].push_back({v, wt});
    }

    void solve() {
        vector<vector<long long>> dist(V, vector<long long>(V, INF));
        vector<vector<bool>> negative(V, vector<bool>(V, false));
        for (int i = 0; i < V; i++)
            dist[i][i] = 0;

        for (int u = 0; u < V; u++) {
            for (auto edge : adj[u]) {
                int v = edge.first;
                long long wt = edge.second;
                dist[u][v] = min(dist[u][v], wt);
            }
        }

        for (int k = 0; k < V; k++) {
            for (int i = 0; i < V; i++) {
                for (int j = 0; j < V; j++) {
                    if (dist[i][k] == INF || dist[k][j] == INF)
                        continue;
                    dist[i][j] = min(dist[i][j],
                        dist[i][k] + dist[k][j]);
                }
            }
        }

        for (int k = 0; k < V; k++) {
            if (dist[k][k] >= 0)
                continue;
            for (int i = 0; i < V; i++) {
                for (int j = 0; j < V; j++) {
                    if (dist[i][k] != INF && dist[k][j] != INF)
                        negative[i][j] = true;
                }
            }
        }

        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (negative[i][j])
                    cout << "-INF";
                else if (dist[i][j] == INF)
                    cout << "INF";
                else
                    cout << dist[i][j];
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
        long long wt;
        cin >> u >> v >> wt;
        graph.addEdge(u, v, wt);
    }
    graph.solve();
    return 0;
}
