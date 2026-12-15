#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

struct Point {
    long long x, y;
    bool operator<(const Point& other) const {
        return x < other.x;
    }
};

double dist(const Point& a, const Point& b) {
    long long dx = a.x - b.x;
    long long dy = a.y - b.y;
    return sqrt((double)dx * dx + (double)dy * dy);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<Point> pts(n);
    for (int i = 0; i < n; ++i) {
        cin >> pts[i].x >> pts[i].y;
    }

    if (n <= 1) {
        cout << fixed << setprecision(2) << 0.0 << '\n';
        return 0;
    }

    sort(pts.begin(), pts.end());

    vector<double> dp(n, 1e18);
    dp[0] = dist(pts[0], pts[1]);

    for (int i = 1; i < n - 1; ++i) {
        double best_i = 1e18;
        double step = dist(pts[i], pts[i + 1]);
        for (int j = 0; j < i; ++j) {
            best_i = min(best_i, dp[j] + dist(pts[j], pts[i + 1]));
            dp[j] += step;
        }
        dp[i] = best_i;
    }

    double ans = 1e18;
    for (int j = 0; j < n - 1; ++j) {
        ans = min(ans, dp[j] + dist(pts[j], pts[n - 1]));
    }

    cout << fixed << setprecision(2) << ans << '\n';
    return 0;
}