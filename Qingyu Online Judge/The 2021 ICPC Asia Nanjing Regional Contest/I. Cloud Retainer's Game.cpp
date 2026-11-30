#include <bits/stdc++.h>
using namespace std;
using i64 = int64_t;
struct Main
{
    int n, m;
    i64 H;
    map<i64, int> dp;
    vector<tuple<int, int, int>> a;
    Main()
    {
        cin >> H;
        H <<= 1;
        cin >> n;
        for (int i = 0; i < n; ++i)
        {
            int x, y;
            cin >> x >> y;
            a.emplace_back(x, y, 0);
        }
        cin >> m;
        for (int i = 0; i < m; ++i)
        {
            int x, y;
            cin >> x >> y;
            a.emplace_back(x, y, 1);
        }
        sort(a.begin(), a.end());
        dp[0] = 0;
        for (auto [x, y, t] : a)
        {
            auto u = (x - y + H) % H;
            auto v = (x + y) % H;
            // cout << x << ' ' << y << ' ' << t << ' ' << u << ' ' << v << '\n';
            auto F = dp.find(u), G = dp.find(v);
            if (t == 1)
            {
                if (F != dp.end())
                    F->second++;
                if (G != dp.end())
                    G->second++;
            }
            else
            {
                if (F == dp.end() && G == dp.end())
                    continue;
                int maxx = max(F == dp.end() ? INT_MIN : F->second,
                               G == dp.end() ? INT_MIN : G->second);
                dp[u] = dp[v] = maxx;
            }
        }
        int res = 0;
        for (auto [_, v] : dp)
            res = max(res, v);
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