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
    static inline vector<i64> inv;
    static auto init(int n)
    {
        inv.resize(n + 1);
        inv[1] = 1;
        for (int i = 2; i <= n; ++i)
            inv[i] = (-mod / i) * inv[mod % i] % mod;
    }
    int n;
    vector<int> a;
    Main()
    {
        cin >> n;
        a.resize(n);
        for (auto &i : a)
            cin >> i;
        auto remaining = accumulate(a.begin(), a.end(), 0);
        vector<i64> f(remaining + 2);
        for (int i = 0; i < n; ++i)
        {
            remaining -= a[i];
            const int max_wins = remaining + 1;
            vector<i64> p{1};
            vector<i64> g(max_wins + 1);
            for (int win = 1; win <= max_wins; ++win)
            {
                vector<i64> q(win + a[i]);
                i64 pre = 0;
                for (int j = 0; j < (int)q.size(); ++j)
                {
                    if (j < (int)p.size())
                        (pre += p[j] * inv[win + a[i] - j]) %= mod;
                    q[j] = pre;
                }
                p.swap(q);
                for (int j = 0; j < (int)p.size(); ++j)
                    (g[win] += p[j] * (win + j + f[j + 1])) %= mod;
            }
            f.swap(g);
            cout << (f[1] + mod) % mod << " \n"[i + 1 == n];
        }
    }
};
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    int T = 1;
    Main::init(6000);
    cin >> T;
    while (T--)
        Main();
    return 0;
}
