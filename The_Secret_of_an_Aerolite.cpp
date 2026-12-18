#include <iostream>

using namespace std;

const int MOD = 11380;

int dp[11][11][11][31];

void precompute() {
    for (int d = 0; d <= 30; ++d) {
        dp[0][0][0][d] = 1;
    }

    for (int d = 1; d <= 30; ++d) {
        for (int l1 = 0; l1 <= 10; ++l1) {
            for (int l2 = 0; l2 <= 10; ++l2) {
                for (int l3 = 0; l3 <= 10; ++l3) {
                    if (l1 == 0 && l2 == 0 && l3 == 0) continue;

                    long long ways = 0;

                    if (l1 >= 1) {
                        for (int i = 0; i < l1; ++i) {
                            for (int j = 0; j <= l2; ++j) {
                                for (int k = 0; k <= l3; ++k) {
                                    ways += 1LL * dp[i][j][k][d - 1] * dp[l1 - 1 - i][l2 - j][l3 - k][d];
                                }
                            }
                        }
                    }

                    if (l2 >= 1) {
                        for (int j = 0; j < l2; ++j) {
                            for (int k = 0; k <= l3; ++k) {
                                ways += 1LL * dp[0][j][k][d - 1] * dp[l1][l2 - 1 - j][l3 - k][d];
                            }
                        }
                    }

                    if (l3 >= 1) {
                        for (int k = 0; k < l3; ++k) {
                            ways += 1LL * dp[0][0][k][d - 1] * dp[l1][l2][l3 - 1 - k][d];
                        }
                    }

                    dp[l1][l2][l3][d] = ways % MOD;
                }
            }
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    precompute();

    int l1, l2, l3, d;
    while (cin >> l1 >> l2 >> l3 >> d) {
        if (d == 0) {
            cout << dp[l1][l2][l3][0] << "\n";
        } else {
            int ans = (dp[l1][l2][l3][d] - dp[l1][l2][l3][d - 1] + MOD) % MOD;
            cout << ans << "\n";
        }
    }

    return 0;
}