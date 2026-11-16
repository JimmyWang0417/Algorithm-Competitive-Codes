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
    vector<pair<int, int>> a;
    Main()
    {
        cin >> n >> m;
        a.resize(n + 5);
        for (int i = 1; i <= n; ++i)
            cin >> a[i].first >> a[i].second;
        sort(a.begin() + 1, a.begin() + 1 + n);
        vector<vector<i64>> dp(n + 5, vector<i64>(m + 5, LLONG_MIN / 2));
        vector<stack<int>> st(m + 5);
        for (int i = 0; i <= m; ++i)
        {
            dp[0][i] = 0;
            st[i].push(0);
        }
        for (int i = 1; i <= n; ++i)
        {
            auto [w, c] = a[i];
            for (int j = 0; j <= m; ++j)
                while (!st[j].empty() && dp[st[j].top()][j] - a[st[j].top()].first + 1 < w)
                    st[j].pop();
            vector<int> p;
            for (int j = c; j <= m; ++j)
                if (!st[j - c].empty())
                {
                    dp[i][j] = dp[st[j - c].top()][j - c] + w;
                    p.emplace_back(j);
                }
            for (auto j : p)
            {
                if (!st[j].empty() && dp[i][j] < dp[st[j].top()][j])
                    continue;
                st[j].push(i);
            }
        }
        i64 res = LLONG_MIN;
        for (int i = 0; i <= n; ++i)
            res = max(res, dp[i][m]);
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
