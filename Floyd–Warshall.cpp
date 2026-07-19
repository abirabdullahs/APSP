const int INF = 1e9;

void floydWarshall(vector<vector<int>> &dist, int n) {

    for (int k = 0; k < n; k++) {

        for (int i = 0; i < n; i++) {

            for (int j = 0; j < n; j++) {

                dist[i][k] == INF || dist[k][j] == INF)
                    continue;

                
                dist[i][j] = min(dist[i][j],
                                 dist[i][k] + dist[k][j]);
            }
        }
    }
}
