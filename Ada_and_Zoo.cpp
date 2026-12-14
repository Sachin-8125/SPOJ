#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        int V = N * N;
        vector<long long> h(V);
        for (int i = 0; i < V; i++) cin >> h[i];

        const long long INF = (long long)1e18;
        vector<vector<long long>> d(V, vector<long long>(V, INF));
        for (int i = 0; i < V; i++) d[i][i] = 0;
        for (int r = 0; r < N; r++) {
            for (int c = 0; c < N; c++) {
                int u = r * N + c;
                int dr[4] = {-1, 1, 0, 0};
                int dc[4] = {0, 0, -1, 1};
                for (int k = 0; k < 4; k++) {
                    int nr = r + dr[k], nc = c + dc[k];
                    if (nr < 0 || nr >= N || nc < 0 || nc >= N) continue;
                    int w = nr * N + nc;
                    long long cost = llabs(h[u] - h[w]);
                    d[u][w] = min(d[u][w], cost);
                }
            }
        }
        for (int k = 0; k < V; k++)
            for (int i = 0; i < V; i++)
                if (d[i][k] < INF)
                    for (int j = 0; j < V; j++)
                        if (d[i][k] + d[k][j] < d[i][j])
                            d[i][j] = d[i][k] + d[k][j];

        int Q;
        cin >> Q;
        vector<int> term(Q);
        for (int i = 0; i < Q; i++) {
            int x, y;
            cin >> x >> y;
            term[i] = x * N + y;
        }

        int full = (1 << Q) - 1;
        vector<vector<long long>> dp(1 << Q, vector<long long>(V, INF));
        vector<long long> steiner(1 << Q, 0);

        for (int i = 0; i < Q; i++)
            for (int v = 0; v < V; v++)
                dp[1 << i][v] = d[term[i]][v];

        for (int mask = 1; mask <= full; mask++) {
            if (__builtin_popcount(mask) >= 2) {
                for (int sub = (mask - 1) & mask; sub > 0; sub = (sub - 1) & mask) {
                    int other = mask ^ sub;
                    if (sub < other) continue;  
                    for (int v = 0; v < V; v++) {
                        long long c = dp[sub][v] + dp[other][v];
                        if (c < dp[mask][v]) dp[mask][v] = c;
                    }
                }
                vector<long long> tmp(V, INF);
                for (int u = 0; u < V; u++) {
                    for (int v = 0; v < V; v++) {
                        long long c = dp[mask][v] + d[v][u];
                        if (c < tmp[u]) tmp[u] = c;
                    }
                }
                dp[mask] = tmp;
            }
            long long best = INF;
            for (int v = 0; v < V; v++) best = min(best, dp[mask][v]);
            steiner[mask] = (__builtin_popcount(mask) <= 1) ? 0 : best;
        }

        long long total = 0;
        for (int mask = 0; mask <= full; mask++) total += steiner[mask];
        cout << total << "\n";
    }
    return 0;
}