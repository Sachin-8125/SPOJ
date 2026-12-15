#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace std;

const int MOD = 1000000007;
const int FFT_THRESH = 256;

struct cd {
    double x, y;
    cd(double _x = 0.0, double _y = 0.0) : x(_x), y(_y) {}
    cd operator+(const cd& o) const { return cd(x + o.x, y + o.y); }
    cd operator-(const cd& o) const { return cd(x - o.x, y - o.y); }
    cd operator*(const cd& o) const {
        return cd(x * o.x - y * o.y, x * o.y + y * o.x);
    }
    cd conj() const { return cd(x, -y); }
};

void fft(vector<cd>& a, const vector<int>& rev, const vector<cd>& roots) {
    int n = (int)a.size();
    for (int i = 0; i < n; ++i) {
        if (i < rev[i]) swap(a[i], a[rev[i]]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int half = len >> 1;
        for (int i = 0; i < n; i += len) {
            for (int j = 0; j < half; ++j) {
                cd u = a[i + j];
                cd v = a[i + j + half] * roots[half + j];
                a[i + j] = u + v;
                a[i + j + half] = u - v;
            }
        }
    }
}

vector<cd> pack_and_fft(const vector<int>& A, int M, int K,
                        const vector<int>& rev, const vector<cd>& roots) {
    vector<cd> fa(K);
    for (int i = 0; i < M; ++i) {
        fa[i] = cd(A[i] & 32767, A[i] >> 15);
    }
    fft(fa, rev, roots);
    return fa;
}

vector<int> conv_from_fft(const vector<cd>& fa, const vector<cd>& fb, int M, int K,
                          const vector<int>& rev, const vector<cd>& roots) {
    vector<cd> r1(K), r2(K);
    for (int k = 0; k < K; ++k) {
        int k2 = (K - k) & (K - 1);
        cd a0 = (fa[k] + fa[k2].conj()) * cd(0.5, 0.0);
        cd a1 = (fa[k] - fa[k2].conj()) * cd(0.0, -0.5);
        cd b0 = (fb[k] + fb[k2].conj()) * cd(0.5, 0.0);
        cd b1 = (fb[k] - fb[k2].conj()) * cd(0.0, -0.5);
        cd p1 = a1 * b1;
        cd p2 = a1 * b0;
        r1[k] = a0 * b0 + cd(-p1.y, p1.x);
        r2[k] = a0 * b1 + cd(-p2.y, p2.x);
    }
    reverse(r1.begin() + 1, r1.end());
    reverse(r2.begin() + 1, r2.end());
    fft(r1, rev, roots);
    fft(r2, rev, roots);

    vector<int> res(M, 0);
    const long long P15 = 1LL << 15;
    const long long P30 = (1LL << 30) % MOD;
    for (int i = 0; i < 2 * M - 1; ++i) {
        long long c00 = llround(r1[i].x / K) % MOD;
        long long c11 = llround(r1[i].y / K) % MOD;
        long long c01 = llround(r2[i].x / K) % MOD;
        long long c10 = llround(r2[i].y / K) % MOD;
        long long val = (c00 + ((c01 + c10) % MOD) * P15 + c11 * P30) % MOD;
        if (val < 0) val += MOD;
        int idx = (i < M ? i : i - M);
        res[idx] += (int)val;
        if (res[idx] >= MOD) res[idx] -= MOD;
    }
    return res;
}

vector<int> naive_conv(const vector<int>& A, const vector<int>& B, int M) {
    vector<int> res(M, 0);
    for (int i = 0; i < M; ++i) {
        __int128 acc = 0;
        for (int j = 0; j <= i; ++j) {
            acc += (__int128)A[j] * B[i - j];
        }
        for (int j = i + 1; j < M; ++j) {
            acc += (__int128)A[j] * B[i + M - j];
        }
        res[i] = (int)(acc % MOD);
    }
    return res;
}

vector<int> apply_sigma(const vector<int>& A, int mult, int M) {
    vector<int> res(M, 0);
    for (int h = 0; h < M; ++h) {
        int nh = (int)((1LL * h * mult) % M);
        res[nh] += A[h];
        if (res[nh] >= MOD) res[nh] -= MOD;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;

    for (int tc = 1; tc <= T; ++tc) {
        int B, M, N, Q;
        cin >> B >> M >> N >> Q;

        vector<int> F1(M, 0);
        for (int d = 0; d < 26; ++d) {
            F1[d % M]++;
        }
        for (int i = 0; i < M; ++i) {
            F1[i] %= MOD;
        }

        vector<int> F = F1;
        vector<int> G = F1;
        int pB = B % M;

        int K = 1;
        vector<int> rev;
        vector<cd> roots;
        if (M > FFT_THRESH) {
            while (K < 2 * M - 1) K <<= 1;
            int lg = __builtin_ctz(K);
            rev.assign(K, 0);
            for (int i = 0; i < K; ++i) {
                rev[i] = (rev[i >> 1] >> 1) | ((i & 1) << (lg - 1));
            }
            roots.assign(K, cd());
            long double ang = 2.0L * acosl(-1.0L) / K;
            int half = K >> 1;
            for (int j = 0; j < half; ++j) {
                roots[half + j] = cd((double)cosl(ang * j), (double)sinl(ang * j));
            }
            for (int len = half; len >= 2; len >>= 1) {
                int h = len >> 1;
                for (int j = 0; j < h; ++j) {
                    roots[h + j] = roots[len + (j << 1)];
                }
            }
        }

        int msb = 31 - __builtin_clz(N);
        for (int bit = msb - 1; bit >= 0; --bit) {
            bool is_one = (N >> bit) & 1;
            bool need_F = (bit > 0) || is_one;

            // Double: n -> 2n
            vector<int> SF = need_F ? apply_sigma(F, pB, M) : vector<int>();
            vector<int> SG = apply_sigma(G, pB, M);

            vector<int> F_double, P;
            if (M <= FFT_THRESH) {
                if (need_F) F_double = naive_conv(F, SF, M);
                P = naive_conv(F, SG, M);
            } else {
                vector<cd> fa = pack_and_fft(F, M, K, rev, roots);
                vector<cd> fsg = pack_and_fft(SG, M, K, rev, roots);
                P = conv_from_fft(fa, fsg, M, K, rev, roots);
                if (need_F) {
                    vector<cd> fsf = pack_and_fft(SF, M, K, rev, roots);
                    F_double = conv_from_fft(fa, fsf, M, K, rev, roots);
                }
            }

            for (int i = 0; i < M; ++i) {
                G[i] += P[i];
                if (G[i] >= MOD) G[i] -= MOD;
            }
            if (need_F) {
                F.swap(F_double);
                pB = (int)((1LL * pB * pB) % M);
            }

            // Increment: n -> n + 1
            if (is_one) {
                vector<int> T = apply_sigma(F, B % M, M);
                if (M < 26) {
                    F = naive_conv(T, F1, M);
                } else {
                    vector<int> F_next(M);
                    long long s = T[0];
                    for (int k = M - 25; k < M; ++k) s += T[k];
                    s %= MOD;
                    for (int h = 0; h < M; ++h) {
                        F_next[h] = (int)s;
                        if (h + 1 < M) {
                            int sub_idx = h - 25;
                            if (sub_idx < 0) sub_idx += M;
                            s += T[h + 1] - T[sub_idx];
                            if (s >= MOD) s -= MOD;
                            if (s < 0) s += MOD;
                        }
                    }
                    F.swap(F_next);
                }
                for (int i = 0; i < M; ++i) {
                    G[i] += F[i];
                    if (G[i] >= MOD) G[i] -= MOD;
                }
                if (bit > 0) {
                    pB = (int)((1LL * pB * (B % M)) % M);
                }
            }
        }

        cout << "Case " << tc << ":\n";
        for (int q = 0; q < Q; ++q) {
            int H;
            cin >> H;
            cout << G[H] << '\n';
        }
        cout << '\n';
    }

    return 0;
}