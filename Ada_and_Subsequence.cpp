#include <bits/stdc++.h>
using namespace std;

static int solve_one(int N, int M, const array<int, 26> &price,
                     const string &A, const string &B) {
    const string *pA = &A, *pB = &B;
    if (B.size() > A.size()) { pA = &B; pB = &A; }
    const string &S = *pA;
    const string &T = *pB;
    const int n = (int)S.size();
    const int m = (int)T.size();

    vector<int> prev(m + 1, 0), curr(m + 1, 0);
    for (int i = 1; i <= n; ++i) {
        const char sc = S[i - 1];
        const int w = price[sc - 'a'];
        curr[0] = 0;
        const int *pr = prev.data();
        int *cu = curr.data();
        for (int j = 1; j <= m; ++j) {
            int best = pr[j] >= cu[j - 1] ? pr[j] : cu[j - 1];
            if (sc == T[j - 1]) {
                int cand = pr[j - 1] + w;
                if (cand > best) best = cand;
            }
            cu[j] = best;
        }
        prev.swap(curr);
    }
    return prev[m];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> tok;
    for (string s; cin >> s; ) tok.push_back(s);
    if (tok.empty()) return 0;

    size_t pos = 0;
    auto peekInt = [&](size_t p, int &out) -> bool {
        if (p >= tok.size()) return false;
        try {
            size_t used = 0;
            out = stoi(tok[p], &used);
            return used == tok[p].size();
        } catch (...) { return false; }
    };

    struct Case { int n, m; array<int,26> price; string a, b; };
    auto parseCase = [&](size_t p, Case &c, size_t &next) -> bool {
        int n, m;
        if (!peekInt(p, n) || !peekInt(p + 1, m)) return false;
        if (n < 0 || m < 0 || p + 2 + 26 > tok.size()) return false;
        c.n = n; c.m = m;
        size_t q = p + 2;
        for (int k = 0; k < 26; ++k) {
            int v; if (!peekInt(q++, v)) return false;
            c.price[k] = v;
        }
        if (q + 2 > tok.size()) return false;
        c.a = tok[q++];
        c.b = tok[q++];
        next = q;
        return true;
    };

    vector<Case> cases;

    {
        vector<Case> tmp; size_t p = 0; bool ok = true;
        while (p < tok.size()) {
            Case c; size_t nxt;
            if (!parseCase(p, c, nxt)) { ok = false; break; }
            tmp.push_back(std::move(c)); p = nxt;
        }
        if (ok && p == tok.size() && !tmp.empty()) cases = std::move(tmp);
    }
    if (cases.empty()) {
        int T; size_t p = 1; bool ok = peekInt(0, T) && T > 0;
        vector<Case> tmp;
        if (ok) {
            for (int i = 0; i < T; ++i) {
                Case c; size_t nxt;
                if (!parseCase(p, c, nxt)) { ok = false; break; }
                tmp.push_back(std::move(c)); p = nxt;
            }
        }
        if (ok) cases = std::move(tmp);
        else cases.clear();
    }
    if (cases.empty()) return 0;

    for (size_t i = 0; i < cases.size(); ++i) {
        const auto &c = cases[i];
        string A = c.a.substr(0, min<size_t>(c.a.size(), (size_t)max(c.n, 0)));
        string B = c.b.substr(0, min<size_t>(c.b.size(), (size_t)max(c.m, 0)));
        cout << solve_one(c.n, c.m, c.price, A, B);
        if (i + 1 != cases.size()) cout << '\n';
    }
    return 0;
}