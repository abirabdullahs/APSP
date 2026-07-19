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
        adj[v].push_back({u, wt});
    }

    int findCity(long long threshold) {
        vector<vector<long long>> dist(V, vector<long long>(V, INF));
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

        int answer = -1;
        int minimumCount = INT_MAX;
        for (int i = 0; i < V; i++) {
            int count = 0;
            for (int j = 0; j < V; j++) {
                if (i != j && dist[i][j] <= threshold)
                    count++;
            }
            if (count <= minimumCount) {
                minimumCount = count;
                answer = i;
            }
        }
        return answer;
    }
};

int main() {
    int n, m;
    long long threshold;
    cin >> n >> m >> threshold;
    Graph graph(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        long long wt;
        cin >> u >> v >> wt;
        graph.addEdge(u, v, wt);
    }
    cout << graph.findCity(threshold) << '\n';
    return 0;
}
