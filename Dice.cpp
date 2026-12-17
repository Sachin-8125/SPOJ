#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    vector<pair<int, int>> queries(t);
    int maxN = 0;

    for (auto &[n, k] : queries) {
        cin >> n >> k;
        if (n <= 545) {
            maxN = max(maxN, n);
        }
    }

    vector<vector<long double>> dp(maxN + 1);

    dp[0] = vector<long double>(1, 1.0L);

    for (int n = 1; n <= maxN; ++n) {
        dp[n].assign(6 * n + 1, 0.0L);

        for (int sum = n; sum <= 6 * n; ++sum) {
            long double probability = 0.0L;

            for (int face = 1; face <= 6; ++face) {
                int previousSum = sum - face;

                if (previousSum >= 0 &&
                    previousSum < static_cast<int>(dp[n - 1].size())) {
                    probability += dp[n - 1][previousSum];
                }
            }

            dp[n][sum] = probability / 6.0L;
        }
    }

    for (const auto &[n, k] : queries) {
        if (n >= 546 || k < n || k > 6 * n) {
            cout << 0 << '\n';
            continue;
        }

        long double answer = dp[n][k] * 100.0L;

        cout << static_cast<int>(floor(answer + 1e-12L)) << '\n';
    }

    return 0;
}