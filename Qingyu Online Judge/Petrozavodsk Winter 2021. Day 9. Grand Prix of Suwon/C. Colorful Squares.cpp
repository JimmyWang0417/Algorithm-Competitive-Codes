#include <bits/stdc++.h>
template <typename T>
inline void ckmax(T &x, T y)
{
	if (x < y)
		x = y;
}
template <typename T>
inline void ckmin(T &x, T y)
{
	if (x > y)
		x = y;
}
typedef long long ll;
using namespace std;
constexpr int N = 3e5 + 5;
int n, k;
struct Tree
{
	int max;
	int tag;
	inline void update(int val)
	{
		max += val;
		tag += val;
	}
} tree[N * 4];
#define lc (rt << 1)
#define rc (rt << 1 | 1)
inline void pushup(int rt)
{
	tree[rt].max = max(tree[lc].max, tree[rc].max);
}
inline void pushdown(int rt)
{
	if (tree[rt].tag)
	{
		tree[lc].update(tree[rt].tag);
		tree[rc].update(tree[rt].tag);
		tree[rt].tag = 0;
	}
}
inline void update(int rt, int l, int r, int x, int y, int val)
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
multiset<int> se[N];
struct node
{
	int x, y, c;
	inline bool operator < (const node &rhs)
	{
		return x < rhs.x;
	}
} a[N];
int p[N], tot;
inline void ins(int v, int c, int mid)
{
	auto it = se[c].lower_bound(v);
	int l = p[v] - mid, r = p[v];
	if (it != se[c].end())
		ckmin(r, p[*it] - mid - 1);
	if (it != se[c].begin())
	{
		--it;
		ckmax(l, p[*it] + 1);
	}
//	printf("[%d,%d]\n", l, r);
	l = (int)(lower_bound(p + 1, p + 1 + tot, l) - p);
	r = (int)(upper_bound(p + 1, p + 1 + tot, r) - p - 1);
//	printf("%d %d %d:[%d,%d]\n", p[v], c, mid, l, r);
	if (l <= r)
		update(1, 1, tot, l, r, 1);
	se[c].insert(v);
}
inline void del(int v, int c, int mid)
{
//	printf("%d %d %d: beg\n", v, c, mid);
	se[c].erase(se[c].find(v));
	auto it = se[c].lower_bound(v);
	int l = p[v] - mid, r = p[v];
	if (it != se[c].end())
		ckmin(r, p[*it] - mid - 1);
	if (it != se[c].begin())
	{
		--it;
		ckmax(l, p[*it] + 1);
	}
	l = (int)(lower_bound(p + 1, p + 1 + tot, l) - p);
	r = (int)(upper_bound(p + 1, p + 1 + tot, r) - p - 1);
	if (l <= r)
		update(1, 1, tot, l, r, -1);
}
inline bool check(int mid)
{
	bool flag = false;
	for (int i = 1, j = 1; i <= n;)
	{
		while (j <= n && a[i].x + mid >= a[j].x)
		{
			ins(a[j].y, a[j].c, mid);
//			printf("%d\n", tree[1].max);
			++j;
		}
		flag |= (tree[1].max == k);
		int c = a[i].x;
		while (i <= n && a[i].x == c)
		{
			del(a[i].y, a[i].c, mid);
			++i;
		}
	}
	return flag;
}
signed main()
{
	cin.tie(0), cout.tie(0);
	ios::sync_with_stdio(false);
	cin >> n >> k;
	for (int i = 1; i <= n; ++i)
	{
		cin >> a[i].x >> a[i].y >> a[i].c;
		p[i] = a[i].y;
	}
	sort(a + 1, a + 1 + n);
	sort(p + 1, p + 1 + n);
	tot = (int)(unique(p + 1, p + 1 + n) - p - 1);
	for (int i = 1; i <= n; ++i)
		a[i].y = (int)(lower_bound(p + 1, p + 1 + tot, a[i].y) - p);
	int l = 0, r = 2.5e5;
	while (l <= r)
	{
		int mid = (l + r) >> 1;
		if (check(mid))
			r = mid - 1;
		else
			l = mid + 1;
	}
	cout << l << endl;
	return 0;
}
