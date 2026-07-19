#include <iostream>
#include <vector>
using namespace std;

class Graph {
public:
    int V;
    vector<vector<int>> reach;

    Graph(int V) {
        this->V = V;
        reach.assign(V, vector<int>(V, 0));
        for (int i = 0; i < V; i++)
            reach[i][i] = 1;
    }

    void addEdge(int u, int v) {
        reach[u][v] = 1;
    }

    void transitiveClosure() {
        for (int k = 0; k < V; k++) {
            for (int i = 0; i < V; i++) {
                for (int j = 0; j < V; j++) {
                    reach[i][j] = reach[i][j] ||
                        (reach[i][k] && reach[k][j]);
                }
            }
        }
    }

    void printMatrix() {
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                cout << reach[i][j];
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
        cin >> u >> v;
        graph.addEdge(u, v);
    }
    graph.transitiveClosure();
    graph.printMatrix();
    return 0;
}
