#include <bits/stdc++.h>
using namespace std;
using i64 = int64_t;
struct Main
{
    int n;
    vector<int> a;
    struct UnionSet : vector<int>
    {
        using vector<int>::vector;
        UnionSet(size_t _n) : vector(_n) { iota(begin(), end(), 0); }
        auto find(int x)
        {
            if (at(x) == x)
                return x;
            return at(x) = find(at(x));
        }
    };
    Main()
    {
        cin >> n;
        a.resize(n);
        for (int i = 0; i < n; ++i)
            cin >> a[i];
        vector<int> p(n);
        iota(p.begin(), p.end(), 0);
        ranges::sort(p, {}, [&](auto x)
                     { return a[x]; });
        UnionSet L(n), R(n);
        i64 res = 0;
        vector<tuple<int, int, int>> answer;
        for (int i = 0; i < n - 3; ++i)
        {
            // to do
            int u = p[i];
            L[u] = (u + n - 1) % n, R[u] = (u + 1) % n;
            int l = L.find(u), r = R.find(u);
            res += a[u];
            answer.emplace_back(l, u, r);
        }
        res += min({a[p[n - 3]], a[p[n - 2]], a[p[n - 1]]});
        answer.emplace_back(p[n - 3], p[n - 2], p[n - 1]);
        cout << res << '\n';
        for (auto [u, v, w] : answer)
            cout << u + 1 << ' ' << v + 1 << ' ' << w + 1 << '\n';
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