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
using p2 = complex<i64>;
auto dot(p2 x, p2 y)
{
    return (conj(x) * y).real();
}
auto cross(p2 x, p2 y)
{
    return (conj(x) * y).imag();
}
struct Main
{
    struct Cmp
    {
        const vector<p2> *a;
        bool operator()(int i, int j) const
        {
            p2 A = (*a)[i], B = (*a)[j];
            int ha = A.imag() < 0 || (A.imag() == 0 && A.real() < 0);
            int hb = B.imag() < 0 || (B.imag() == 0 && B.real() < 0);
            if (ha != hb)
                return ha < hb;
            i64 c = cross(A, B);
            if (c)
                return c > 0;
            return i < j;
        }
    };
    int n;
    vector<p2> a;
    set<int, Cmp> se;
    multiset<i64> ms;
    auto add(int x)
    {
        auto it = se.lower_bound(x);
        int L = -1, R = -1;
        if (it != se.begin())
            L = *prev(it);
        if (it != se.end())
            R = *it;
        if (L != -1 && R != -1)
            ms.erase(ms.find(cross(a[L], a[R])));
        if (L != -1)
            ms.insert(cross(a[L], a[x]));
        if (R != -1)
            ms.insert(cross(a[x], a[R]));
        se.insert(it, x);
    }
    auto del(int x)
    {
        auto it = se.find(x);
        int L = -1, R = -1;
        if (it != se.begin())
            L = *prev(it);
        if (next(it) != se.end())
            R = *next(it);
        if (L != -1)
            ms.erase(ms.find(cross(a[L], a[x])));
        if (R != -1)
            ms.erase(ms.find(cross(a[x], a[R])));
        se.erase(it);
        if (L != -1 && R != -1)
            ms.insert(cross(a[L], a[R]));
    }
    auto check()
    {
        if (se.size() < 3)
            return false;
        i64 wrap = cross(a[*se.rbegin()], a[*se.begin()]);
        return *ms.begin() >= 0 && wrap >= 0 && max(*ms.rbegin(), wrap) > 0;
    }
    Main() : se(Cmp{&a})
    {
        cin >> n;
        a.resize(n);
        for (int i = 0; i < n; ++i)
        {
            int x, y;
            cin >> x >> y;
            a[i] = p2(x, y);
        }
        int res = INT_MAX;
        for (int r = 0, l = 0; r < n; ++r)
        {
            add(r);
            while (l <= r && check())
            {
                res = min(res, r - l + 1);
                del(l++);
            }
        }
        cout << (res == INT_MAX ? -1 : res) << '\n';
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
