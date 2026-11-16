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
struct fenwick
{
    vector<int> c;
    constexpr static auto lowbit = [](int x)
    {
        return x & (-x);
    };
    fenwick() = default;
    fenwick(size_t n) : c(n + 1, INT_MAX / 2) {}
    auto update(int pos, int val)
    {
        for (int i = pos; i; i -= lowbit(i))
            c[i] = min(c[i], val);
    }
    auto query(int pos)
    {
        int res = INT_MAX / 2;
        for (int i = pos; i < (int)c.size(); i += lowbit(i))
            res = min(res, c[i]);
        return res;
    }
};
struct Main
{
    int n;
    vector<pair<int, int>> a;
    vector<int> p;
    fenwick tree;
    Main()
    {
        cin >> n;
        int res = 0;
        for (int i = 0, maxx = INT_MIN, now = INT_MIN; i < n; ++i)
        {
            int l, r;
            cin >> l >> r;
            maxx = max(maxx, r);
            if (l <= now)
                continue;
            now = maxx, res++;
        }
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
