#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
using namespace std;

class Graph {
public:
    int V;
    vector<vector<double>> best;

    Graph(const vector<vector<double>>& rate) {
        V = rate.size();
        best = rate;
        for (int i = 0; i < V; i++)
            best[i][i] = max(best[i][i], 1.0);
    }

    bool hasArbitrage() {
        for (int k = 0; k < V; k++) {
            for (int i = 0; i < V; i++) {
                for (int j = 0; j < V; j++) {
                    best[i][j] = max(best[i][j],
                        best[i][k] * best[k][j]);
                }
            }
        }
        const double EPS = 1e-12;
        for (int i = 0; i < V; i++) {
            if (best[i][i] > 1.0 + EPS)
                return true;
        }
        return false;
    }
};

int main() {
    int n;
    cin >> n;
    vector<vector<double>> rate(n, vector<double>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            cin >> rate[i][j];
    }
    Graph graph(rate);
    cout << (graph.hasArbitrage() ? "YES" : "NO") << '\n';
    return 0;
}
