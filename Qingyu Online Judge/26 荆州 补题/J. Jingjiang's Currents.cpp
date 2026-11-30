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
    int n, m;
    vector<vector<pair<int, int>>> G;
    vector<bool> vis;
    vector<int> dis;
    Main()
    {
        cin >> n >> m;
        G.resize(n + 5);
        for (int i = 1; i <= m; ++i)
        {
            int u, v, a, b;
            cin >> u >> v >> a >> b;

            int d = (a != b);
            if (a == 1)
                swap(u, v);
            G[u].emplace_back(v, d);
            G[v].emplace_back(u, -d);
        }
        vis.resize(n + 5), dis.resize(n + 5);
        vis[1] = true;
        queue<int> q;
        q.push(1);
        while (!q.empty())
        {
            int u = q.front();
            q.pop();

            for (auto [v, delta] : G[u])
            {
                int value = dis[u] + delta;
                if (!vis[v])
                {
                    vis[v] = true;
                    dis[v] = value;
                    q.push(v);
                }
                else if (dis[v] != value)
                {
                    cout << -1 << '\n';
                    return;
                }
            }
        }
        auto minn = *min_element(dis.begin() + 1, dis.begin() + 1 + n);
        i64 res = 0;
        for (int i = 1; i <= n; ++i)
            res += dis[i] - minn;
        cout << res << '\n';
    }
};
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    int T = 1;
    // cin >> T;
    while (T--)
        Main();
    return 0;
}
