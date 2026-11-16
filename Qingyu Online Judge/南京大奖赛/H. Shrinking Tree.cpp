#include <bits/stdc++.h>
using namespace std;

using ll = long long;

constexpr int MOD = 998244353;
constexpr int MAXN = 400000;

int fac[MAXN + 1], ifac[MAXN + 1];

int qpow(int a, int b) {
    int res = 1;
    while (b) {
        if (b & 1) res = (ll)res * a % MOD;
        a = (ll)a * a % MOD;
        b >>= 1;
    }
    return res;
}

int C(int n, int m) {
    if (n < 0 || m < 0 || m > n) return 0;
    return (ll)fac[n] * ifac[m] % MOD * ifac[n - m] % MOD;
}

void add(int &x, int y) {
    x += y;
    if (x >= MOD) x -= MOD;
}

void solve() {
    int n, k;
    cin >> n >> k;

    vector<int> a(n + 1);
    int root = 1;

    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        // 相同权值时，编号大的点作为代表。
        if (a[i] >= a[root]) root = i;
    }

    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    vector<int> parent(n + 1), order;
    order.reserve(n);
    order.push_back(root);

    for (int i = 0; i < n; ++i) {
        int u = order[i];
        for (int v : g[u]) {
            if (v == parent[u]) continue;
            parent[v] = u;
            order.push_back(v);
        }
    }

    vector<int> sz(n + 1, 1), mx(n + 1);
    iota(mx.begin(), mx.end(), 0);

    auto better = [&](int x, int y) {
        if (a[x] != a[y]) return a[x] > a[y];
        return x > y;
    };

    for (int i = n - 1; i > 0; --i) {
        int u = order[i], fa = parent[u];
        sz[fa] += sz[u];
        if (better(mx[u], mx[fa])) mx[fa] = mx[u];
    }

    vector<int> prob(n, 0);
    int invTotal = qpow(C(n - 1, k), MOD - 2);

    for (int s = 1; s <= k + 1; ++s) {
        prob[s] = (ll)C(n - s - 1, k - s + 1)
                  * invTotal % MOD;
    }

    vector<int> coef(n + 1, 0);

    for (int u = 1; u <= n; ++u) {
        if (u == root) continue;
        add(coef[mx[u]], prob[sz[u]]);
        add(coef[root], prob[n - sz[u]]);
    }

    int ans = 0;
    for (int i = 1; i <= n; ++i) {
        add(ans, (ll)a[i] * coef[i] % MOD);
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    fac[0] = 1;
    for (int i = 1; i <= MAXN; ++i)
        fac[i] = (ll)fac[i - 1] * i % MOD;

    ifac[MAXN] = qpow(fac[MAXN], MOD - 2);
    for (int i = MAXN; i >= 1; --i)
        ifac[i - 1] = (ll)ifac[i] * i % MOD;

    int T;
    cin >> T;
    while (T--) solve();
}
