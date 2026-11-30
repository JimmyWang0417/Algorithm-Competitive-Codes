#include <bits/stdc++.h>
using namespace std;
using i64 = int64_t;
struct Main
{
    int n;
    vector<int> a, b;
    vector<vector<int>> G;
    vector<i64> f, g;
    auto dfs(int u, int _fa) -> void
    {
        f[u] = g[u] = 0;
        int fr = 0, se = 0;
        for (auto v : G[u])
        {
            if (v == _fa)
                continue;
            dfs(v, u);
            g[u] += f[v];
            if (b[v] == 3)
            {
                if (a[v] > a[fr])
                {
                    se = fr;
                    fr = v;
                }
                else if (a[v] > a[se])
                    se = v;
            }
        }
        for (auto v : G[u])
        {
            if (v == _fa)
                continue;
            f[u] = max({f[u], a[v] + g[u], g[u] - f[v] + a[v] + g[v] + a[fr == v ? se : fr]});
        }
    }
    Main()
    {
        cin >> n;
        a.resize(n + 5), b.resize(n + 5);
        G.resize(n + 5);
        f.resize(n + 5), g.resize(n + 5);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];
        for (int i = 1; i <= n; ++i)
            cin >> b[i];
        for (int i = 1; i < n; ++i)
        {
            int u, v;
            cin >> u >> v;
            G[u].emplace_back(v);
            G[v].emplace_back(u);
        }
        dfs(1, 0);
        cout << f[1] + a[1] << '\n';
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