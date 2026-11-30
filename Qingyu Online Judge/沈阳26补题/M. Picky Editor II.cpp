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
constexpr int mod1 = 998244353;
constexpr int mod2 = 1e9 + 7;
constexpr int base = 13331;
struct Main
{
    static inline vector<i64> power1, power2;
    static auto ensure(size_t n)
    {
        power1 = power2 = {1};
        while (power1.size() <= n)
            power1.emplace_back(power1.back() * base % mod1);
        while (power2.size() <= n)
            power2.emplace_back(power2.back() * base % mod2);
    }
    int n;
    string s, t;
    vector<i64> hsh1, hsh2;
    auto calc1(int l, int r)
    {
        auto res = hsh1[r];
        if (l)
            (res += mod1 - hsh1[l - 1] * power1[r - l + 1] % mod1) %= mod1;
        return res;
    }
    auto calc2(int l, int r)
    {
        auto res = hsh2[r];
        if (l)
            (res += mod2 - hsh2[l - 1] * power2[r - l + 1] % mod2) %= mod2;
        return res;
    }
    auto bind(int l, int r)
    {
        return (calc1(l, r) << 32) | calc2(l, r);
    }
    auto check()
    {
        int m = (int)hsh1.size();
        for (int k = 0; (2 << k) <= m; ++k)
        {
            int len = 1 << k;
            auto it = mp[k].find(bind(m - len, m - 1));
            if (it == mp[k].end())
                continue;
            int d = m - it->second - 1;
            if (m - 2 * d >= 0 && bind(m - 2 * d, m - 1 - d) == bind(m - d, m - 1))
                return false;
            // int l = m - 2 * len, r = m - len - 1;
        }
        return true;
    }
    auto add(char c)
    {
        hsh1.emplace_back(((hsh1.empty() ? 0 : hsh1.back()) * base + c) % mod1);
        hsh2.emplace_back(((hsh2.empty() ? 0 : hsh2.back()) * base + c) % mod2);
        int m = (int)hsh1.size();
        for (int k = 0; (2 << k) <= m; ++k)
        {
            int len = 1 << k;
            int l = m - 2 * len - 1, r = m - len - 1;
            if (l >= len - 1)
                mp[k].erase(bind(l - len + 1, l));
            if (r >= len - 1)
                mp[k][bind(r - len + 1, r)] = r;
        }
        t += c;
    }
    auto del()
    {
        int m = (int)hsh1.size();
        if (!m)
            return;
        for (int k = 0; (2 << k) <= m; ++k)
        {
            int len = 1 << k;
            int l = m - 2 * len - 1, r = m - len - 1;
            if (r >= len - 1)
                mp[k].erase(bind(r - len + 1, r));
            if (l >= len - 1)
                mp[k][bind(l - len + 1, l)] = l;
        }
        hsh1.pop_back(), hsh2.pop_back();
        t.pop_back();
    }
    vector<unordered_map<i64, int>> mp;
    Main()
    {
        cin >> s;
        n = (int)s.length();
        ensure(n);
        {
            for (int l = 1; 2 * l <= n; l *= 2)
            {
                mp.emplace_back();
                mp.back().reserve(l);
            }
        }

        for (char c : s)
        {
            if (c == '-')
                del();
            else
            {
                add(c);
                if (!check())
                    del();
            }
        }
        cout << (t.empty() ? "-" : t) << '\n';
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
