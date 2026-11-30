#include <bits/stdc++.h>
using namespace std;
using i64 = int64_t;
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
    int n;
    p2 P, Q;
    vector<p2> p;
    auto solve1(p2 C)
    {
        vector<p2> a, b;
        for (int i = 0; i < n; ++i)
        {
            if ((p[i] - C).imag() < 0)
                a.emplace_back(p[i]);
            else
                b.emplace_back(p[i]);
        }
        auto compare = [&](auto x, auto y)
        { return cross(x - C, y - C) > 0; };
        ranges::sort(a, compare);
        ranges::sort(b, compare);
        // for (auto i : a)
        //     cout << i << ' ';
        // cout << '\n';
        // for (auto i : b)
        //     cout << i << ' ';
        // cout << '\n';
        i64 res = 0;
        for (int t = 0; t < 2; ++t)
        {
            for (int i = 0; i < (int)a.size(); ++i)
            {
                auto it = upper_bound(b.begin(), b.end(), C + C - a[i], compare);
                res += (i64)(b.end() - it) * (it - b.begin());
                // cout << a[i] << ' ' << res << '\n';
            }
            swap(a, b);
        }
        return res;
    }
    auto solve2()
    {
        vector<p2> a, b;
        for (int i = 0; i < n; ++i)
        {
            if (cross(p[i] - P, p[i] - Q) > 0)
                a.emplace_back(p[i]);
            else
                b.emplace_back(p[i]);
        }
        // for (auto i : a)
        //     cout << i << ' ';
        // cout << '\n';
        // for (auto i : b)
        //     cout << i << ' ';
        // cout << '\n';
        i64 res = 0;
        for (int t = 0; t < 2; ++t)
        {
            vector<p2> c = b, d = b;
            auto compareP = [&](auto x, auto y)
            { return cross(x - P, y - P) > 0; };
            auto compareQ = [&](auto x, auto y)
            { return cross(x - Q, y - Q) > 0; };
            ranges::sort(c, compareP);
            ranges::sort(d, compareQ);
            for (int i = 0; i < (int)a.size(); ++i)
            {
                auto L = upper_bound(c.begin(), c.end(), P + P - a[i], compareP);
                auto R = upper_bound(d.begin(), d.end(), Q + Q - a[i], compareQ);
                res += (i64)(L - c.begin()) * (d.end() - R);
                // cout << a[i] << ' ' << res << '\n';
            }
            swap(a, b);
            swap(P, Q);
        }
        swap(P, Q);
        return res;
    }
    Main()
    {
        cin >> n;
        p.resize(n);
        {
            int x, y;
            cin >> x >> y;
            P = p2(x, y);
        }
        {
            int x, y;
            cin >> x >> y;
            Q = p2(x, y);
        }
        for (int i = 0; i < n; ++i)
        {
            int x, y;
            cin >> x >> y;
            p[i] = p2(x, y);
        }
        cout << solve1(P) + solve1(Q) - 2 * solve2() << '\n';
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