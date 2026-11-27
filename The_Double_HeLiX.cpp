#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n && n != 0) {
        vector<long long> a(n);
        for (auto& x : a) cin >> x;

        int m;
        cin >> m;
        vector<long long> b(m);
        for (auto& x : b) cin >> x;

        int i = 0, j = 0;
        long long sumA = 0, sumB = 0, answer = 0;

        while (i < n && j < m) {
            if (a[i] < b[j]) {
                sumA += a[i++];
            } else if (b[j] < a[i]) {
                sumB += b[j++];
            } else {
                answer += max(sumA, sumB) + a[i];
                sumA = sumB = 0;
                ++i;
                ++j;
            }
        }

        while (i < n) sumA += a[i++];
        while (j < m) sumB += b[j++];

        answer += max(sumA, sumB);
        cout << answer << '\n';
    }

    return 0;
}