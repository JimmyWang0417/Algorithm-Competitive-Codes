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
constexpr int inv6 = (mod + 1) / 6;
constexpr int M = 4;
struct matrix : array<array<i64, M>, M>
{
    constexpr static auto I()
    {
        matrix res{};
        for (int i = 0; i < M; ++i)
            res[i][i] = 1;
        return res;
    }
    auto friend operator*(const matrix &lhs, const matrix &rhs)
    {
        matrix res{};
        for (int i = 0; i < M; ++i)
            for (int k = 0; k < M; ++k)
                for (int j = 0; j < M; ++j)
                    (res[i][j] += lhs[i][k] * rhs[k][j]) %= mod;
        return res;
    }
};
struct line : array<i64, M>
{
    auto friend operator*(const line &lhs, const matrix &rhs)
    {
        line res{};
        for (int i = 0; i < M; ++i)
            for (int j = 0; j < M; ++j)
                (res[j] += lhs[i] * rhs[i][j]) %= mod;
        return res;
    }
    auto friend operator+(const line &lhs, const line &rhs)
    {
        line res{};
        for (int i = 0; i < M; ++i)
            res[i] = (lhs[i] + rhs[i]) % mod;
        return res;
    }
    auto friend operator-(const line &lhs, const line &rhs)
    {
        line res{};
        for (int i = 0; i < M; ++i)
            res[i] = (lhs[i] - rhs[i]) % mod;
        return res;
    }
};
struct SegmentTree
{
    struct node
    {
        line ans{};
        matrix tag = matrix::I();
        auto update(const matrix &v)
        {
            ans = ans * v;
            tag = tag * v;
        }
    };
    int n;
    vector<node> tree;
#define lc(rt) ((rt) << 1)
#define rc(rt) (((rt) << 1) | 1)
    auto pushup(int rt)
    {
        tree[rt].ans = tree[lc(rt)].ans + tree[rc(rt)].ans;
    }
    auto pushdown(int rt)
    {
        if (tree[rt].tag != matrix::I())
        {
            tree[lc(rt)].update(tree[rt].tag);
            tree[rc(rt)].update(tree[rt].tag);
            tree[rt].tag = matrix::I();
        }
    }
    auto build(int rt, int l, int r, const vector<line> &info) -> void
    {
        if (l == r)
        {
            tree[rt].ans = info[l];
            return;
        }
        int mid = (l + r) >> 1;
        build(lc(rt), l, mid, info);
        build(rc(rt), mid + 1, r, info);
        pushup(rt);
    }
    auto update(int rt, int l, int r, int x, int y, const matrix &v) -> void
    {
        if (r < x || l > y)
            return;
        if (x <= l && r <= y)
        {
            tree[rt].update(v);
            return;
        }
        int mid = (l + r) >> 1;
        pushdown(rt);
        update(lc(rt), l, mid, x, y, v);
        update(rc(rt), mid + 1, r, x, y, v);
        pushup(rt);
    }
    auto query(int rt, int l, int r, int x, int y)
    {
        if (r < x || l > y)
            return line{};
        if (x <= l && r <= y)
            return tree[rt].ans;
        int mid = (l + r) >> 1;
        pushdown(rt);
        return query(lc(rt), l, mid, x, y) + query(rc(rt), mid + 1, r, x, y);
    }
    auto update(int x, int y, const matrix &v)
    {
        update(1, 0, n - 1, x, y, v);
    }
    auto query(int x, int y)
    {
        return query(1, 0, n - 1, x, y);
    }
    SegmentTree(const vector<line> &info) : n((int)info.size())
    {
        int sz = 1;
        while (sz < n)
            sz <<= 1;
        tree.resize(sz << 1);
        build(1, 0, n - 1, info);
    }
};
struct Main
{
    int n, m;
    vector<int> a;
    vector<line> dp;
    vector<bool> vis;
    vector<matrix> mat;
    auto matrixV(i64 x)
    {
        matrix res{};
        res[0][0] = 1;
        res[0][1] = x;
        res[0][2] = x * x % mod;
        res[0][3] = x * x % mod * x % mod;
        res[1][1] = 1;
        res[1][2] = 2 * x % mod;
        res[1][3] = 3 * x % mod * x % mod;
        res[2][2] = 1;
        res[2][3] = 3 * x % mod;
        res[3][3] = 1;
        return res;
    }
    auto dfs(int u, int limit, i128 x)
    {
        if (u == -1)
            return line{1};
        if (!limit && vis[u])
            return dp[u];
        int up = limit ? (int)((x >> u) & 1) : 1;
        auto res = dfs(u - 1, limit && up == 0, x);
        if (up)
            res = res + dfs(u - 1, limit, x) * mat[u];
        if (!limit)
        {
            vis[u] = true;
            dp[u] = res;
        }
        return res;
    }
    auto calc(i128 r)
    {
        return r < 0 ? line{} : dfs(n - 1, 1, r);
    }
    Main()
    {
        if (!(cin >> n >> m))
            return;
        a.resize(n);
        for (auto &i : a)
            cin >> i;
        dp.resize(n);
        vis.resize(n);
        mat.resize(n);
        for (int i = 0; i < n; ++i)
            mat[i] = matrixV(a[i]);
        auto toi128 = [](string s)
        {
            i128 x = 0;
            for (auto c : s)
                x = x * 2 + c - '0';
            return x;
        };
        struct Query
        {
            int o, v;
            i128 l, r;
        };
        vector<Query> Q(m);
        vector<i128> p;
        p.reserve(2 * m);
        for (auto &[o, v, l, r] : Q)
        {
            string L, R;
            cin >> o >> L >> R;
            l = toi128(L), r = toi128(R);
            if (o == 1)
                cin >> v;
            p.push_back(l);
            p.push_back(r + 1);
        }
        sort(p.begin(), p.end());
        p.erase(unique(p.begin(), p.end()), p.end());
        vector<line> info(p.size() - 1);
        auto pre = calc(p[0] - 1);
        for (int i = 0; i < (int)info.size(); ++i)
        {
            auto cur = calc(p[i + 1] - 1);
            info[i] = cur - pre;
            pre = cur;
        }
        SegmentTree tree(info);
        for (auto [o, v, l, r] : Q)
        {
            int x = (int)(lower_bound(p.begin(), p.end(), l) - p.begin());
            int y = (int)(lower_bound(p.begin(), p.end(), r + 1) - p.begin() - 1);
            if (o == 1)
                tree.update(x, y, matrixV(v));
            else
            {
                auto res = tree.query(x, y);
                cout << ((res[1] * res[1] % mod * res[1] % mod -
                          3 * res[1] % mod * res[2] % mod +
                          2 * res[3] % mod) %
                             mod +
                         mod) *
                            inv6 % mod
                     << '\n';
            }
        }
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
