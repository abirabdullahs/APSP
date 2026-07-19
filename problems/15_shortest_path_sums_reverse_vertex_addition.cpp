#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class Graph {
public:
    int V;
    vector<vector<long long>> dist;

    Graph(const vector<vector<long long>>& matrix) {
        V = matrix.size();
        dist = matrix;
    }

    vector<long long> reverseAdditionSums(vector<int> order) {
        vector<bool> active(V, false);
        vector<long long> answer(V, 0);
        for (int index = V - 1; index >= 0; index--) {
            int k = order[index];
            active[k] = true;
            for (int i = 0; i < V; i++) {
                for (int j = 0; j < V; j++) {
                    dist[i][j] = min(dist[i][j],
                        dist[i][k] + dist[k][j]);
                }
            }
            long long sum = 0;
            for (int i = 0; i < V; i++) {
                if (!active[i])
                    continue;
                for (int j = 0; j < V; j++) {
                    if (active[j])
                        sum += dist[i][j];
                }
            }
            answer[index] = sum;
        }
        return answer;
    }
};

int main() {
    int n;
    cin >> n;
    vector<vector<long long>> matrix(n, vector<long long>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            cin >> matrix[i][j];
    }
    vector<int> order(n);
    for (int i = 0; i < n; i++) {
        cin >> order[i];
        order[i]--;
    }
    Graph graph(matrix);
    vector<long long> answer = graph.reverseAdditionSums(order);
    for (int i = 0; i < n; i++) {
        cout << answer[i];
        if (i + 1 < n)
            cout << ' ';
    }
    cout << '\n';
    return 0;
}
