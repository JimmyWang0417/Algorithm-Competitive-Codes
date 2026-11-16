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
template <typename T = int>
constexpr auto quickpow(i64 a, T b = mod - 2)
{
    i64 res = 1;
    while (b)
    {
        if (b & 1)
            (res *= a) %= mod;
        (a *= a) %= mod;
        b >>= 1;
    }
    return res;
}
struct Main
{
    auto update(vector<pair<int, int>> &p)
    {
        auto q = p;
        ranges::sort(q);
        p.clear();
        for (auto i : q)
        {
            while (!p.empty() && p.back().second <= i.second)
                p.pop_back();
            p.emplace_back(i);
        }
    }
    array<vector<pair<int, int>>, 6> a;
    vector<pair<int, int>> X, Y;
    auto dfs(int u, int ed, int P, int D, vector<pair<int, int>> &p)
    {
        if (u == ed)
        {
            p.emplace_back(P, D);
            return;
        }
        for (auto [x, y] : a[u])
            dfs(u + 1, ed, P + x, D + y, p);
    }
    auto calc(int i, int j)
    {
        return (i64)min((int)1e8, X[i].first + Y[j].first) * (X[i].second + Y[j].second);
    }
    auto solve(int l, int r, int L, int R) -> i64
    {
        if (l > r || L > R)
            return LLONG_MIN;
        int mid = (l + r) >> 1, p = L;
        i64 res = calc(mid, L);
        for (int i = L + 1; i <= R; ++i)
        {
            auto now = calc(mid, i);
            if (now > res)
            {
                res = now;
                p = i;
            }
        }
        i64 ans = max({res,
                       solve(l, mid - 1, p, R),
                       solve(mid + 1, r, L, p)});
        return ans;
    }
    Main()
    {
        for (int i = 0; i < 6; ++i)
        {
            int c;
            cin >> c;
            a[i].resize(c);
        }
        for (int i = 0; i < 6; ++i)
            for (auto &[x, y] : a[i])
                cin >> x >> y;
        dfs(0, 3, 0, 0, X);
        dfs(3, 6, 0, 0, Y);
        update(X), update(Y);
        cout << fixed << setprecision(12) << 1 + (f80)solve(0, (int)X.size() - 1, 0, (int)Y.size() - 1) / 1e16 << '\n';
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
