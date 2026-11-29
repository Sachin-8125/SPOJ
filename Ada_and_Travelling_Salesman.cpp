#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, q;
    if (!(cin >> n >> q)) return 0;

    vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    vector<vector<int>> adj(n);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> parent(n, -1);
    vector<int> order;
    order.reserve(n);
    
    order.push_back(0);
    for (int i = 0; i < n; ++i) {
        int u = order[i];
        for (int v : adj[u]) {
            if (v != parent[u]) {
                parent[v] = u;
                order.push_back(v);
            }
        }
    }

    vector<long long> down(n, 0);
    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        for (int v : adj[u]) {
            if (v != parent[u]) {
                long long weight = max(0LL, a[v] - a[u]);
                down[u] = max(down[u], weight + down[v]);
            }
        }
    }

    vector<long long> up(n, 0);
    for (int i = 0; i < n; ++i) {
        int u = order[i];
        
        long long max1 = up[u];
        long long max2 = 0;
        int max1_child = -1;

        for (int v : adj[u]) {
            if (v != parent[u]) {
                long long val = max(0LL, a[v] - a[u]) + down[v];
                if (val > max1) {
                    max2 = max1;
                    max1 = val;
                    max1_child = v;
                } else if (val > max2) {
                    max2 = val;
                }
            }
        }

        for (int v : adj[u]) {
            if (v != parent[u]) {
                long long weight = max(0LL, a[u] - a[v]);
                if (v == max1_child) {
                    up[v] = weight + max2;
                } else {
                    up[v] = weight + max1;
                }
            }
        }
    }

    for (int i = 0; i < q; ++i) {
        int u;
        cin >> u;
        cout << max(down[u], up[u]) << "\n";
    }

    return 0;
}