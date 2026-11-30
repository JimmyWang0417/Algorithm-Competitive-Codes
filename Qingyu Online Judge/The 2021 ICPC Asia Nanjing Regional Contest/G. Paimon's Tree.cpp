#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/priority_queue.hpp>
using namespace std;
typedef int64_t i64;
typedef uint64_t u64;
typedef __int128_t i128;
typedef __uint128_t u128;
typedef __float80 f80;
typedef __float128 f128;
constexpr int mod = 998244353;
struct Main
{
    int n;
    vector<int> a;
    vector<vector<int>> G;
    vector<vector<int>> fa, sze;
    auto dfs(int u, int _fa, int root) -> void
    {
        fa[root][u] = _fa;
        sze[root][u] = 1;
        for (auto v : G[u])
        {
            if (v == _fa)
                continue;
            dfs(v, u, root);
            sze[root][u] += sze[root][v];
        }
    }
    Main()
    {
        cin >> n;
        a.resize(n + 1);
        fa.resize(n + 5, vector<int>(n + 5));
        sze.resize(n + 5, vector<int>(n + 5));
        G.resize(n + 5);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];
        for (int i = 1; i <= n; ++i)
        {
            int u, v;
            cin >> u >> v;
            G[u].emplace_back(v);
            G[v].emplace_back(u);
        }
        for (int i = 1; i <= n + 1; ++i)
            dfs(i, 0, i);
        vector<vector<array<i64, 3>>> f(n + 5, vector<array<i64, 3>>(n + 5, {LLONG_MIN / 2, LLONG_MIN / 2, LLONG_MIN / 2}));
        for (int i = 1; i <= n + 1; ++i)
        {
            f[i][i][0] = 0;
            for (auto j : G[i])
                f[i][j][1] = 0;
            for (auto j : G[i])
                for (auto k : G[i])
                {
                    if (j == k)
                        continue;
                    f[j][k][2] = 0;
                }
        }
        for (int t = 1; t <= n; ++t)
        {
            vector<vector<array<i64, 3>>> g(n + 5, vector<array<i64, 3>>(n + 5, {LLONG_MIN / 2, LLONG_MIN / 2, LLONG_MIN / 2}));
            for (int u = 1; u <= n + 1; ++u)
                for (int v = 1; v <= n + 1; ++v)
                {
                    g[u][v][0] = max(f[u][v][0], a[t] + max(f[u][v][1], f[v][u][1]));
                    if (t <= n - sze[u][v])
                        g[u][v][1] = max(f[u][v][1], a[t] + max(f[u][fa[u][v]][1], f[u][v][2]));
                    if (t <= n - sze[u][v] - sze[v][u])
                        g[u][v][2] = max(f[u][v][2], a[t] + max(f[u][fa[u][v]][2], f[fa[v][u]][v][2]));
                }
            f.swap(g);
        }
        i64 res = LLONG_MIN;
        for (int u = 1; u <= n + 1; ++u)
            for (int v = 1; v <= n + 1; ++v)
                res = max(res, f[u][v][0]);
        cout << res << '\n';
    }
};
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    int T = 1;
    cin >> T;
    while (T--)
        Main();
    return 0;
}
