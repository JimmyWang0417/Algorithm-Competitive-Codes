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
using p2 = complex<i64>;
auto dot(p2 x, p2 y)
{
    return (conj(x) * y).real();
}
auto cross(p2 x, p2 y)
{
    return (i128)x.real() * y.imag() - (i128)x.imag() * y.real();
}
auto orient(p2 x, p2 y, p2 z)
{
    return cross(y - x, z - x);
}
auto calc(p2 p, i64 k)
{
    return k * p.real() + p.imag();
}
using polygon = vector<p2>;
struct SegmentTree
{
    static auto halfConvexHull(polygon p) // 下凸包，逆时针给出
    {
        sort(p.begin(), p.end(), [](auto x, auto y)
             { return pair{x.real(), x.imag()} < pair{y.real(), y.imag()}; });
        polygon st;
        for (auto q : p)
        {
            while (st.size() >= 2 && orient(st.back(), st[st.size() - 2], q) >= 0)
                st.pop_back();
            st.push_back(q);
        }
        return st;
    }
    struct node : array<polygon, 2>
    {
        auto update()
        {
            for (int i = 0; i < 2; ++i)
                at(i) = halfConvexHull(at(i));
        }
        auto get(int c, i64 k)
        {
            auto &A = at(c);
            while (A.size() > 1 && calc(A[A.size() - 2], k) <= calc(A.back(), k))
                A.pop_back();
            return A.empty() ? LLONG_MAX / 2 : calc(A.back(), k);
        }
    };
#define lc (rt << 1)
#define rc (rt << 1 | 1)
    auto insert(int rt, int l, int r, int pos, int c, p2 val)
    {
        tree[rt][c].emplace_back(val);
        if (l == r)
            return;
        int mid = (l + r) >> 1;
        if (pos <= mid)
            insert(lc, l, mid, pos, c, val);
        else
            insert(rc, mid + 1, r, pos, c, val);
    }
    auto build(int rt, int l, int r)
    {
        tree[rt].update();
        if (l == r)
            return;
        int mid = (l + r) >> 1;
        build(lc, l, mid);
        build(rc, mid + 1, r);
    }
    auto query(int rt, int l, int r, int x, int y, int c, i64 k)
    {
        if (r < x || l > y)
            return LLONG_MAX / 2;
        if (x <= l && r <= y)
            return tree[rt].get(c, k);
        int mid = (l + r) >> 1;
        return min(query(lc, l, mid, x, y, c, k),
                   query(rc, mid + 1, r, x, y, c, k));
    }
    auto insert(int pos, int c, p2 val) { insert(1, 1, n, pos, c, val); }
    auto build() { build(1, 1, n); }
    auto query(int x, int y, int c, i64 k) { return query(1, 1, n, x, y, c, k); }
    int n;
    vector<node> tree;
    SegmentTree() {}
    SegmentTree(int _n) : n(_n), tree(_n * 4) {}
};
struct Main
{
    int n, m, q;
    vector<int> a, b;
    vector<bool> c;
    int mina;
    vector<i64> A, B;
    auto disA(int u, int v)
    {
        i64 d = (u <= v) ? (A[v] - A[u]) : (A[v] - A[u] + A[0]);
        return min(d, A[0] - d);
    }
    auto disB(int u, int v)
    {
        return B[u] + B[v];
    }
    auto disC(int u, int v)
    {
        return (i64)(a[u] + a[v]) * mina;
    }
    SegmentTree tree;
    Main()
    {
        cin >> n >> m >> q;
        a.resize(n + 1), c.resize(n + 1);
        b.resize(m);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];
        mina = *min_element(a.begin() + 1, a.begin() + 1 + n);
        for (int i = 0; i < m; ++i)
        {
            cin >> b[i];
            c[b[i]] = true;
        }
        {
            A.resize(n + 1);
            for (int i = 1; i <= n; ++i)
                A[i] = A[i - 1] + (i64)a[i - 1] * a[i];
            A[0] = A[n] + (i64)a[n] * a[1];
        }
        B.resize(n + 1, LLONG_MAX / 2);
        if (!b.empty())
        {
            ranges::sort(b, {}, [&](auto x)
                         { return a[x]; });
            int S = b.front();
            for (int i = 1; i <= n; ++i)
            {
                B[i] = (i64)a[i] * a[S];
                if (c[i])
                    B[i] = min(B[i], disC(i, S));
            }
            B[S] = 0;
            vector<bool> vis(n);
            priority_queue<pair<i64, int>, vector<pair<i64, int>>, greater<>> que;
            for (int i = 1; i <= n; ++i)
                que.emplace(B[i], i);
            while (!que.empty())
            {
                int u = que.top().second;
                que.pop();
                if (vis[u])
                    continue;
                vis[u] = true;
                for (auto v : {(u + n - 2) % n + 1, u % n + 1})
                {
                    auto w = (i64)a[u] * a[v];
                    if (B[v] > B[u] + w)
                        que.emplace(B[v] = B[u] + w, v);
                }
            }
        }
        vector<i64> answer(q);
        vector<tuple<int, int, int>> que;
        for (int i = 0; i < q; ++i)
        {
            int u, v;
            cin >> u >> v;
            if (!c[u])
                swap(u, v);
            if (c[u] && c[v])
                answer[i] = min((i64)a[u] * a[v], disC(u, v));
            else
            {
                answer[i] = min(disA(u, v), disB(u, v));
                if (c[u])
                    que.emplace_back(a[u], v, i);
            }
        }
        {
            tree = SegmentTree(n);
            for (int i = 1; i <= n; ++i)
            {
                tree.insert(i, 0, p2(a[i], A[i]));
                tree.insert(i, 1, p2(a[i], -A[i]));
            }
            tree.build();
            ranges::sort(que);
            for (auto [au, v, id] : que)
            {
                array<i64, 4> p = {tree.query(1, v - 1, 0, au),
                                   tree.query(v, n, 0, au),
                                   tree.query(1, v, 1, au),
                                   tree.query(v + 1, n, 1, au)};
                answer[id] = min({answer[id],
                                  p[0] - A[v] + A[0],
                                  p[1] - A[v],
                                  p[2] + A[v],
                                  p[3] + A[v] + A[0]});
            }
        }

        for (auto i : answer)
            cout << i << '\n';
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
