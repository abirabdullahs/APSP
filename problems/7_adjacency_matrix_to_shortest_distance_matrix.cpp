#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

class Graph {
public:
    int V;
    const long long INF = LLONG_MAX / 4;
    vector<vector<long long>> dist;

    Graph(const vector<vector<long long>>& matrix) {
        V = matrix.size();
        dist.assign(V, vector<long long>(V, INF));
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (matrix[i][j] != -1)
                    dist[i][j] = matrix[i][j];
            }
            dist[i][i] = 0;
        }
    }

    void floydWarshall() {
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
    }

    void printMatrix() {
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (dist[i][j] == INF)
                    cout << -1;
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
    int V;
    cin >> V;
    vector<vector<long long>> matrix(V, vector<long long>(V));
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++)
            cin >> matrix[i][j];
    }
    Graph graph(matrix);
    graph.floydWarshall();
    graph.printMatrix();
    return 0;
}
