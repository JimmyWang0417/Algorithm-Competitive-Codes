#include <bits/stdc++.h>
#include <cassert>
using namespace std;

// #define LOCAL
#ifdef LOCAL
#define dbg(...) fprintf(stderr, ##__VA_ARGS__)
#else
#define dbg(...) 42
#endif

using LL = long long;
#define all(x) (x).begin(), (x).end()
#define allr(x) (x).rbegin(), (x).rend()

template <class S>
inline bool updmx(S &x, const S y)
{
    if (x < y)
    {
        x = y;
        return 1;
    }
    return 0;
}

struct Main
{
    int n, ans = 0;
    vector<int> a, b;
    void main()
    {
        read();
        work();
        cout << (n - ans) << "\n";
    }
    void read()
    {
        cin >> n;
        a.assign(n + 1, 0);
        b.assign(n + 1, 0);
        for (int i = 1; i <= n; ++i)
        {
            cin >> a[i];
            b[a[i]] = i;
        }
    }
    vector<int> get_neighbor_x(const int y)
    {
        vector<int> r{};
        if (y - 1 >= 1)
            r.push_back(b[y - 1]);
        if (y + 1 <= n)
            r.push_back(b[y + 1]);
        return r;
    }
    bool exist(const int x, const int y, const vector<int> ban_x, const vector<int> ban_y) const
    {
        // #ifdef LOCAL
        //         dbg("& exist (%d, %d) o:", x, y);
        //         for (auto i : o)
        //             dbg(" %d", i);
        //         dbg("\n");
        // #endif
        for (const int dx : {-1, 1})
        {
            const int nx = x + dx;
            if (nx < 1 || nx > n)
                continue;
            const int ny = a[nx];
            if (binary_search(all(ban_x), nx))
                continue;
            if (binary_search(all(ban_y), ny))
                continue;
            // dbg("\tnx=%d ny=%d\n", nx, ny);
            assert(y != ny);
            if (abs(ny - y) == 1)
                return 1;
        }
        return 0;
    }
    void check(vector<int> o)
    {
        sort(all(o));
        o.erase(unique(all(o)), o.end());
        const int m = int(o.size());
        vector<int> ban_y(m);
        for (int i = 0; i < m; ++i)
            ban_y[i] = a[o[i]];
#ifdef LOCAL
        dbg("* o:");
        for (auto x : o)
            dbg(" %d", x);
        dbg("\n");
#endif
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < m; ++j)
                if (!exist(o[i], a[o[j]], o, ban_y))
                    return;
#ifdef LOCAL
        dbg("updmx(ans, %d)\n", m);
#endif
        updmx(ans, m);
    }
    void work()
    {
        for (int i = 1; i <= n; ++i)
        {
            vector<int> r{i}, ck{};
            if (i - 1 >= 1)
            {
                auto o = get_neighbor_x(a[i - 1]);
                r.insert(r.end(), all(o));
            }
            if (i + 1 <= n)
            {
                auto o = get_neighbor_x(a[i + 1]);
                r.insert(r.end(), all(o));
            }
            sort(all(r));
            r.erase(unique(all(r)), r.end());
            const int m = int(r.size());
            for (int s = 1; s < (1 << m); ++s)
            {
                ck.clear();
                for (int i = 0; i < m; ++i)
                    if (s >> i & 1)
                        ck.push_back(r[i]);
                check(ck);
            }
        }
    }
};

signed main()
{
#ifndef LOCAL
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
#endif
    Main{}.main();
    return 0;
}
