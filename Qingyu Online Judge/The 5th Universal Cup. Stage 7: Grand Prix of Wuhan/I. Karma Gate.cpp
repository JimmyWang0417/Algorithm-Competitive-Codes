#include <bits/stdc++.h>
using namespace std;
using i64 = int64_t;
template <typename T>
constexpr auto quickpow(i64 a, T b, int mod)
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
struct LinkCutTree
{
    struct node
    {
        int ch[2], fa;
        bool rev;
        auto reverse() { rev ^= 1; }
    };
    vector<node> tree;
#define fa(x) tree[x].fa
#define lc(x) tree[x].ch[0]
#define rc(x) tree[x].ch[1]
    auto direction(int x) { return rc(fa(x)) == x; }
    auto nroot(int x) { return lc(fa(x)) == x || rc(fa(x)) == x; }
    auto pushdown(int x)
    {
        if (tree[x].rev)
        {
            if (lc(x))
                tree[lc(x)].reverse();
            if (rc(x))
                tree[rc(x)].reverse();
            swap(lc(x), rc(x));
            tree[x].rev = false;
        }
    }
    auto rotate(int x)
    {
        int y = fa(x), z = fa(y), k = direction(x), w = tree[x].ch[k ^ 1];
        if (nroot(y))
            tree[z].ch[direction(y)] = x;
        fa(x) = z;
        tree[x].ch[k ^ 1] = y;
        fa(y) = x;
        tree[y].ch[k] = w;
        if (w)
            fa(w) = y;
    }
    auto splay(int x)
    {
        stack<int, vector<int>> st;
        st.push(x);
        for (int y = x; nroot(y); y = fa(y))
            st.push(fa(y));
        while (!st.empty())
        {
            pushdown(st.top());
            st.pop();
        }
        while (nroot(x))
        {
            if (nroot(fa(x)))
                rotate(direction(fa(x)) == direction(x) ? fa(x) : x);
            rotate(x);
        }
    }
    auto access(int x)
    {
        for (int y = 0; x; x = fa(y = x))
        {
            splay(x);
            rc(x) = y;
        }
    }
    auto findroot(int x)
    {
        access(x);
        splay(x);
        while (pushdown(x), lc(x))
            x = lc(x);
        return x;
    }
    auto makeroot(int x)
    {
        access(x);
        splay(x);
        tree[x].reverse();
    }
    auto split(int x, int y)
    {
        makeroot(x);
        access(y);
        splay(y);
    }
    auto link(int x, int y)
    {
        makeroot(x);
        fa(x) = y;
        splay(y);
    }
    auto cut(int x, int y)
    {
        split(x, y);
        fa(x) = lc(y) = 0;
    }
    LinkCutTree() = default;
    LinkCutTree(int n) : tree(n + 5) {}
#undef lc
#undef rc
#undef fa
};
struct SegmentTree
{
    struct node
    {
        int tag, min, cnt;
        auto update(int v)
        {
            tag += v;
            min += v;
        }
    };
#define lc (rt << 1)
#define rc (rt << 1 | 1)
    int n;
    vector<node> tree;
    auto pushup(int rt)
    {
        tree[rt].min = min(tree[lc].min, tree[rc].min);
        tree[rt].cnt = (tree[rt].min == tree[lc].min ? tree[lc].cnt : 0) +
                       (tree[rt].min == tree[rc].min ? tree[rc].cnt : 0);
    }
    auto pushdown(int rt)
    {
        if (tree[rt].tag)
        {
            tree[lc].update(tree[rt].tag);
            tree[rc].update(tree[rt].tag);
            tree[rt].tag = 0;
        }
    }
    auto build(int rt, int l, int r)
    {
        tree[rt].tag = 0;
        if (l == r)
        {
            tree[rt].min = l;
            tree[rt].cnt = 1;
            return;
        }
        int mid = (l + r) >> 1;
        build(lc, l, mid);
        build(rc, mid + 1, r);
        pushup(rt);
    }
    auto update(int rt, int l, int r, int x, int y, int v)
    {
        if (r < x || l > y)
            return;
        if (x <= l && r <= y)
            return tree[rt].update(v);
        int mid = (l + r) >> 1;
        pushdown(rt);
        update(lc, l, mid, x, y, v);
        update(rc, mid + 1, r, x, y, v);
        pushup(rt);
    }
    auto query(int rt, int l, int r, int x, int y) -> pair<int, int>
    {
        if (r < x || l > y)
            return pair{INT_MAX, 0};
        if (x <= l && r <= y)
            return pair{tree[rt].min, tree[rt].cnt};
        int mid = (l + r) >> 1;
        pushdown(rt);
        auto [A, B] = query(lc, l, mid, x, y);
        auto [C, D] = query(rc, mid + 1, r, x, y);
        auto res = min(A, C), cnt = (A == res ? B : 0) + (C == res ? D : 0);
        return pair{res, cnt};
    }
    auto dfs(int rt, int l, int r)
    {
        if (l == r)
        {
            cerr << tree[rt].min << ' ';
            return;
        }
        int mid = (l + r) >> 1;
        pushdown(rt);
        dfs(lc, l, mid);
        dfs(rc, mid + 1, r);
        pushup(rt);
    }
    auto print()
    {
        dfs(1, 1, n);
        cerr << '\n';
    }
    auto build() { build(1, 1, n); }
    auto update(int x, int y, int v) { update(1, 1, n, x, y, v); }
    auto query(int x, int y) { return query(1, 1, n, x, y); }
    SegmentTree() = default;
    SegmentTree(int _n) : n(_n), tree(_n * 4) {}
};
struct Main
{
    int n, m;
    vector<pair<int, int>> a;
    LinkCutTree lct;
    SegmentTree tree;
    vector<int> cnt;
    array<int, 4> ccnt;
    Main()
    {
        cin >> n >> m;
        cnt.resize(n + 5);
        ccnt = {n};
        a.resize(m + 5);
        for (int i = 1; i <= m; ++i)
            cin >> a[i].first >> a[i].second;
        lct = LinkCutTree(n);
        auto add = [&](int x)
        {
            ccnt[cnt[x]]--;
            cnt[x]++;
            ccnt[cnt[x]]++;
        };
        auto del = [&](int x)
        {
            ccnt[cnt[x]]--;
            cnt[x]--;
            ccnt[cnt[x]]++;
        };
        vector<int> p(m + 5);
        for (int i = 1, j = 1; i <= m; ++i)
        {
            auto [x, y] = a[i];
            while (lct.findroot(x) == lct.findroot(y))
            {
                auto [xx, yy] = a[j];
                lct.cut(xx, yy);
                del(xx), del(yy);
                j++;
            }
            lct.link(x, y);
            add(x), add(y);
            // cout << ' ' << j << ' ' << i << '\n';
            while (ccnt[3])
            {
                auto [xx, yy] = a[j];
                lct.cut(xx, yy);
                del(xx), del(yy);
                j++;
            }
            p[i] = j;
            // cout << j << ' ' << i << '\n';
        }
        tree = SegmentTree(m);
        tree.build();
        vector<int> mp(n + 5);
        i64 ans = 0;
        for (int i = 1; i <= m; ++i)
        {
            auto [x, y] = a[i];
            tree.update(mp[x] + 1, i, 1);
            tree.update(mp[y] + 1, i, 1);
            auto [res, cnt] = tree.query(p[i], i);
            // cout << i << ": " << p[i] << ' ' << res << ' ' << cnt << '\n';
            ans += cnt;
            mp[x] = mp[y] = i;
        }
        cout << ans << '\n';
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
