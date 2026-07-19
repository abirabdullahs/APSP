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
    vector<vector<long long>> dist;
    vector<vector<int>> nextVertex;

    Graph(int V) {
        this->V = V;
        adj.resize(V);
    }

    void addEdge(int u, int v, long long wt) {
        adj[u].push_back({v, wt});
    }

    void floydWarshall() {
        dist.assign(V, vector<long long>(V, INF));
        nextVertex.assign(V, vector<int>(V, -1));
        for (int i = 0; i < V; i++) {
            dist[i][i] = 0;
            nextVertex[i][i] = i;
        }

        for (int u = 0; u < V; u++) {
            for (auto edge : adj[u]) {
                int v = edge.first;
                long long wt = edge.second;
                if (wt < dist[u][v]) {
                    dist[u][v] = wt;
                    nextVertex[u][v] = v;
                }
            }
        }

        for (int k = 0; k < V; k++) {
            for (int i = 0; i < V; i++) {
                for (int j = 0; j < V; j++) {
                    if (dist[i][k] == INF || dist[k][j] == INF)
                        continue;
                    long long newDistance = dist[i][k] + dist[k][j];
                    if (newDistance < dist[i][j]) {
                        dist[i][j] = newDistance;
                        nextVertex[i][j] = nextVertex[i][k];
                    }
                }
            }
        }
    }

    vector<int> getPath(int source, int destination) {
        if (nextVertex[source][destination] == -1)
            return {};
        vector<int> path;
        int current = source;
        path.push_back(current);
        while (current != destination) {
            current = nextVertex[current][destination];
            path.push_back(current);
        }
        return path;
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
    int source, destination;
    cin >> source >> destination;
    graph.floydWarshall();
    vector<int> path = graph.getPath(source, destination);
    if (path.empty()) {
        cout << "NO PATH\n";
        return 0;
    }
    cout << "Distance: " << graph.dist[source][destination] << '\n';
    cout << "Path: ";
    for (int i = 0; i < (int)path.size(); i++) {
        cout << path[i];
        if (i + 1 < (int)path.size())
            cout << ' ';
    }
    cout << '\n';
    return 0;
}
