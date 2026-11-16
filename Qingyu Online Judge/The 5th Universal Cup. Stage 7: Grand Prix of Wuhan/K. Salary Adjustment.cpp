#include <bits/stdc++.h>
#include <cassert>
using namespace std;

// #define LOCAL
#ifdef LOCAL
#define dbg(...) fprintf(stderr, ##__VA_ARGS__)
#else
#define dbg(...) 42
#endif

using LL = long long;

constexpr int MOD = 998244353;
LL ksm(LL a, LL b)
{
    a %= MOD;
    LL r = 1;
    while (b)
    {
        if (b & 1)
            r = r * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return r;
}

constexpr int N = int(1e6) + 5;
LL fc[N], fc_inv[N], inv[N];
const bool __init_fc = []() -> bool
{
    fc[0] = fc_inv[0] = 1;
    for (int i = 1; i < N; ++i)
        fc[i] = fc[i - 1] * i % MOD;
    fc_inv[N - 1] = ksm(fc[N - 1], MOD - 2);
    for (int i = N - 2; i > 0; --i)
        fc_inv[i] = fc_inv[i + 1] * (i + 1) % MOD;
    for (int i = 1; i < N; ++i)
        inv[i] = fc_inv[i] * fc[i - 1] % MOD;
#ifdef LOCAL
    for (int i = 0; i < N; ++i)
        assert(fc[i] * fc_inv[i] % MOD == 1);
    for (int i = 1; i < N; ++i)
        assert(inv[i] * i % MOD == 1);
#endif
    return 1;
}();

struct Main
{
    int n;
    vector<vector<int>> e;
    vector<int> a, b;
    LL ans;
    void main()
    {
        read();
        build_tree();
        work();
        cout << ans << "\n";
    }
    void read()
    {
        cin >> n;
        e.assign(n + 1, {});
        for (int u = 2; u <= n; ++u)
        {
            int fa;
            cin >> fa;
            e[fa].push_back(u);
        }
        a.assign(n + 1, 0);
        b.assign(n + 1, 0);
        for (int u = 1; u <= n; ++u)
            cin >> a[u];
        for (int u = 1; u <= n; ++u)
            cin >> b[u];
    }
    void build_tree()
    {
        vector<vector<int>> adj(n + 1);
        vector<int> in(n + 1);
        auto dfs = [&](auto &&self, int u) -> void
        {
            for (auto v : e[u])
            {
                if (b[v] > a[u] || b[u] < a[v])
                {
                    adj[u].push_back(v);
                    in[v] = 1;
                }
                self(self, v);
            }
        };
        dfs(dfs, 1);
        swap(e, adj);
        for (int u = 1; u <= n; ++u)
        {
            assert(in[u] == 0 || in[u] == 1);
            if (in[u] == 0)
                e[0].push_back(u);
        }
    }
    void work()
    {
        ans = fc[n + 1];
        auto dfs = [&](auto &&self, int u) -> int
        {
            int sz = 1;
            for (auto v : e[u])
                sz += self(self, v);
            ans = ans * inv[sz] % MOD;
            dbg("sz[%d] = %d\n", u, sz);
            return sz;
        };
        dfs(dfs, 0);
    }
};

int main()
{
#ifndef LOCAL
    cin.tie(nullptr)->sync_with_stdio(false);
#endif
    int t;
    cin >> t;
    while (t--)
        Main{}.main();
}
