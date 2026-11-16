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
using polygon = vector<p2>;
namespace std
{
    template <typename T>
    auto operator<=>(const complex<T> &lhs, const complex<T> &rhs)
    {
        return pair{lhs.real(), lhs.imag()} <=> pair{rhs.real(), rhs.imag()};
    }
}
auto dot(p2 x, p2 y)
{
    return (conj(x) * y).real();
}
auto cross(p2 x, p2 y)
{
    return (conj(x) * y).imag();
}
auto orient(p2 x, p2 y, p2 z)
{
    return cross(y - x, z - x);
}
auto adjust(polygon &p)
{
    rotate(p.begin(), min_element(p.begin(), p.end()), p.end());
}
auto convexHull(polygon p)
{
    adjust(p);
    auto compare = [&](auto x, auto y)
    {
        auto d = orient(p.front(), x, y);
        if (!d)
            return norm(x - p.front()) < norm(y - p.front());
        else
            return d > 0;
    };
    sort(p.begin() + 1, p.end(), compare);
    polygon st;
    for (auto q : p)
    {
        while (st.size() >= 2 && orient(st.back(), st[st.size() - 2], q) >= 0)
            st.pop_back();
        st.emplace_back(q);
    }
    return st;
}
auto inConvexHull(const polygon &p, const p2 &q)
{
    for (int i = 0; i < (int)p.size(); ++i)
        if (orient(q, p[i], p[(i + 1) % (int)p.size()]) <= 0)
            return false;
    return true;
}
struct Main
{
    int n, m;
    polygon a, b, p;
    p2 other;
    auto solve4()
    {
        if (p.size() != 4)
            return;
        other = p2(LLONG_MAX, LLONG_MAX);
        for (auto q : a)
        {
            if (q == p[0] || q == p[1] || q == p[2] || q == p[3])
                continue;
            if (cross(p[0] - q, p[2] - q) == 0 ||
                cross(p[1] - q, p[3] - q) == 0)
                continue;
            other = q;
            break;
        }
    }
    auto solve()
    {
        p2 Q;
        {
            int x, y;
            cin >> x >> y;
            Q = p2(x, y);
        }
        { // 判断是否在凸包内
            if (p.size() <= 2)
            {
                cout << "-1\n";
                return;
            }
            if (p.front() == Q)
            {
                cout << "-1\n";
                return;
            }
            auto it = upper_bound(p.begin() + 1, p.end(), Q, [&](auto x, auto y)
                                  { return orient(p.front(), x, y) > 0; });
            if (it == p.end() || prev(it) == p.begin())
            {
                cout << "-1\n";
                return;
            }
            auto X = *prev(it), Y = *it;
            if (orient(Q, X, Y) <= 0)
            {
                cout << "-1\n";
                return;
            }
            if (prev(it) == p.begin() + 1 && orient(p.front(), X, Q) == 0)
            {
                cout << "-1\n";
                return;
            }
            if (next(it) == p.end() && orient(p.front(), Y, Q) == 0)
            {
                cout << "-1\n";
                return;
            }
        }
        auto print= [&](polygon answer)
        {
            cout << answer.size() << '\n';
            for (auto i : answer)
                cout << mp[i] << ' ';
            cout << '\n';
        };
        if (p.size() == 3)
        {
            print(p);
            return;
        }
        else
        { //
            p2 X1{}, Y1{}, X2{}, Y2{};
            {
                auto X = p.front();
                auto it = upper_bound(p.begin() + 1, p.end(), Q, [&](auto x, auto y)
                                      { return orient(p.front(), x, y) > 0; });
                auto Y = *prev(it), Z = *it;
                if (orient(p.front(), Q, Y) == 0)
                    X1 = X, Y1 = Y;
                else
                {
                    print({p.front(), Y, Z});
                    return;
                }
            }
            {
                auto X = b.front();
                auto it = upper_bound(b.begin() + 1, b.end(), Q, [&](auto x, auto y)
                                      { return orient(b.front(), x, y) > 0; });
                auto Y = *prev(it), Z = *it;
                if (orient(b.front(), Q, Y) == 0)
                    X2 = X, Y2 = Y;
                else
                {
                    print({X, Y, Z});
                    return;
                }
            }
            if (p.size() == 4)
            {
                if (other == p2(LLONG_MAX, LLONG_MAX))
                    print({X1, X2, Y1, Y2});
                else
                {
                    polygon now;
                    now = convexHull({X1, X2, other});
                    if (inConvexHull(now, Q))
                    {
                        print(now);
                        return;
                    }
                    now = convexHull({X2, Y1, other});
                    if (inConvexHull(now, Q))
                    {
                        print(now);
                        return;
                    }
                    now = convexHull({Y1, Y2, other});
                    if (inConvexHull(now, Q))
                    {
                        print(now);
                        return;
                    }
                    now = convexHull({Y2, X1, other});
                    if (inConvexHull(now, Q))
                    {
                        print(now);
                        return;
                    }
                    print({X1, X2, Y1, Y2});
                }
            }
            else
            {
                auto getOther = [&]()
                {
                    for (auto q : p)
                    {
                        if (q == X1 || q == Y1 || q == X2 || q == Y2)
                            continue;
                        return q;
                    }
                    return p2{};
                };
                other = getOther();
                {
                    polygon now;
                    now = convexHull({X1, X2, other});
                    if (inConvexHull(now, Q))
                    {
                        print(now);
                        return;
                    }
                    now = convexHull({X2, Y1, other});
                    if (inConvexHull(now, Q))
                    {
                        print(now);
                        return;
                    }
                    now = convexHull({Y1, Y2, other});
                    if (inConvexHull(now, Q))
                    {
                        print(now);
                        return;
                    }
                    now = convexHull({Y2, X1, other});
                    if (inConvexHull(now, Q))
                    {
                        print(now);
                        return;
                    }
                    print({X1, X2, Y1, Y2});
                }
            }
        }
    }
    map<p2, int> mp;
    Main()
    {
        cin >> n >> m;
        a.resize(n);
        for (int i = 0; i < n; ++i)
        {
            int x, y;
            cin >> x >> y;
            a[i] = p2(x, y);
            mp[a[i]] = i + 1;
        }
        p = convexHull(a);
        b = p, rotate(b.begin(), b.begin() + 1, b.end());
        solve4();
        while (m--)
            solve();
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
