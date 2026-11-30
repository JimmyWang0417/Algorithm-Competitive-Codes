#include <bits/stdc++.h>
using namespace std;
using i64 = int64_t;
constexpr int mod = 1e9 + 7;
constexpr int M = 4;
struct matrix : array<array<i64, M>, M>
{
    // matrix() = default;
    // matrix(const matrix &rhs) : array<array<i64, M>, M>(rhs) {}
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
    // line() = default;
    // line(const line &rhs) : array<i64, M>(rhs) {}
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
};
struct SegmentTree
{
    struct node
    {
        line ans;
        matrix tag;
        auto update(matrix v)
        {
            ans = ans * v;
            tag = tag * v;
        }
    };
#define lc (rt << 1)
#define rc (rt << 1 | 1)
    int n;
    vector<node> tree;
    auto pushup(int rt)
    {
        tree[rt].ans = tree[lc].ans + tree[rc].ans;
    }
    auto pushdown(int rt)
    {
        if (tree[rt].tag == matrix::I())
            return;
        tree[lc].update(tree[rt].tag);
        tree[rc].update(tree[rt].tag);
        tree[rt].tag = matrix::I();
    }
    auto build(int rt, int l, int r, const vector<int> &a)
    {
        tree[rt].tag = matrix::I();
        if (l == r)
        {
            tree[rt].ans = {1, a[l], (i64)a[l] * a[l] % mod, 0};
            return;
        }
        int mid = (l + r) >> 1;
        build(lc, l, mid, a);
        build(rc, mid + 1, r, a);
        pushup(rt);
    }
    auto update(int rt, int l, int r, int x, int y, matrix val)
    {
        if (r < x || l > y)
            return;
        if (x <= l && r <= y)
            return tree[rt].update(val);
        int mid = (l + r) >> 1;
        pushdown(rt);
        update(lc, l, mid, x, y, val);
        update(rc, mid + 1, r, x, y, val);
        pushup(rt);
    }
    auto query(int rt, int l, int r, int x, int y) -> i64
    {
        if (r < x || l > y)
            return 0;
        if (x <= l && r <= y)
            return tree[rt].ans.back();
        int mid = (l + r) >> 1;
        pushdown(rt);
        return (query(lc, l, mid, x, y) + query(rc, mid + 1, r, x, y)) % mod;
    }
    auto build(const vector<int> &a) { build(1, 1, n, a); }
    auto update(int x, int y, matrix val) { update(1, 1, n, x, y, val); }
    auto query(int x, int y) { return query(1, 1, n, x, y); }
    SegmentTree() = default;
    SegmentTree(int _n) : n(_n), tree(_n * 4) {}
};
struct Main
{
    int n, m, q;
    vector<int> a;
    auto matrixV(int x)
    {
        matrix res{};
        res[0][0] = 1;
        res[0][1] = x;
        res[0][2] = (i64)x * x % mod;
        res[1][1] = 1;
        res[1][2] = (i64)2 * x % mod;
        res[2][2] = 1;
        res[3][3] = 1;
        return res;
    }
    auto matrixA()
    {
        matrix res{};
        res[0][0] = res[1][1] = res[2][2] = res[3][3] = 1;
        res[2][3] = 1;
        return res;
    }
    SegmentTree tree;
    vector<tuple<int, int, int>> p;
    Main()
    {
        cin >> n >> m >> q;
        a.resize(n + 5);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];
        tree = SegmentTree(n);
        tree.build(a);
        p.resize(m + 1);
        for (int i = 1; i <= m; ++i)
        {
            auto &[l, r, x] = p[i];
            cin >> l >> r >> x;
        }
        vector<i64> answer(q);
        vector<vector<tuple<int, int, int, int>>> que(m + 1);
        for (int i = 0; i < q; ++i)
        {
            int l, r, x, y;
            cin >> l >> r >> x >> y;
            if (x > 0)
                que[x - 1].emplace_back(l, r, i, -1);
            que[y].emplace_back(l, r, i, 1);
        }
        for (int i = 0; i <= m; ++i)
        {
            if (i)
            {
                auto [l, r, x] = p[i];
                tree.update(l, r, matrixV(x));
            }
            tree.update(1, n, matrixA());
            for (auto [l, r, id, c] : que[i])
                (answer[id] += c * tree.query(l, r)) %= mod;
        }
        for (auto i : answer)
            cout << (i + mod) % mod << '\n';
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