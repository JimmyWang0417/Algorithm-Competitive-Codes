#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
using namespace std;
typedef long long ll;
constexpr int mod = 1e9 + 7;
inline ll quickpow(ll a, int b = mod - 2)
{
	ll res = 1;
	while (b)
	{
		if (b & 1)
			(res *= a) %= mod;
		(a *= a) %= mod;
		b >>= 1;
	}
	return res;
}
ll inv1[37][37], inv2[37][37];
ll pre[37];
inline void init()
{
	pre[0] = 1;
	for (int i = 1; i <= 30; ++i)
		pre[i] = pre[i - 1] * pre[i - 1] % mod * ((1 << i) - 1) % mod;
	for (int i = 0; i <= 30; ++i)
		for (int j = 0; j < i; ++j)
			inv1[i][j] = ((1 << i) - 1) * quickpow(((1 << i) - 1) - ((1 << j) - 1)) % mod;
}
int p[37], tot;
inline void work()
{
	int n, m;
	cin >> n;
	m = 1;
	while ((1 << m) - 1 < n)
		++m;
	if ((1 << m) - 1 == n)
	{
		ll ans = 0, times = quickpow(pre[m]) * quickpow(n) % mod;
		for (int u = 1; u <= m; ++u)
		{
			int cnt = 1 << (u - 1), szeu = (1 << (m - u + 1)) - 1;
			ll res = times * szeu % mod;
			for (int v = 1; v < u; ++v)
			{
				int szev = (1 << (m - v + 1)) - 1;
				(res *= szev * quickpow(szev -  szeu) % mod) %= mod;
			}
			(ans += res * cnt) %= mod;
		}
		cout << ans << '\n';
	}
	else
	{
		p[tot = 1] = n;
		for (int i = 1; i <= tot; ++i)
		{
			int other = p[i] - (1 << (m - i)) + 1;
			if (other >= (1 << (m - i - 1)))
				other -= (1 << (m - i - 1));
			if (other == 0)
				continue;
			p[++tot] = (1 << (m - i - 1)) - 1 + other;
		}
		ll ans = 0, times = n;
		for (int i = 1; i <= tot; ++i)
			(times *= p[i]) %= mod;
		for (int i = 1; i <= m; ++i)
		{
			int cnt = (n - ((1 << (m - 1)) - 1)) / (1 << (m - i));
			(times *= quickpow((1 << (m - i + 1)) - 1, cnt)) %= mod;
		}
		for (int i = 1; i < m; ++i)
		{
			int cnt = (((1 << m) - 1) - n) / ((1 << (m - i)));
			(times *= quickpow((1 << (m - i)) - 1, cnt)) %= mod;
		}
		times = quickpow(times);
		for (int i = 1; i <= tot; ++i)
		{
			ll res = times * p[i] % mod;
			for (int j = 1; j < i; ++j)
				(res *= p[j] * quickpow(p[j] - p[i]) % mod) %= mod;
			(ans += res) %= mod;
		}
		for (int i = 1; i <= tot; ++i)
			for (int j = 0; j <= m; ++j)
				inv2[i][j] = p[i] * quickpow(p[i] - ((1 << (m - j + 1)) - 1)) % mod;
		for (int i = 1; i <= m; ++i)
		{
			for (int j = min(tot, i - 1), las = 0; j >= 1; --j)
			{
				int cnt = (p[j] - ((1 << (m - j)) - 1)) / (1 << (m - i)) - las;
				ll res = times * ((1 << (m - i + 1)) - 1) % mod;
				for (int k = j + 1; k < i; ++k)
					(res *= inv1[m - k + 1][m - i + 1]) %= mod;
				for (int k = j; k >= 1; --k)
					(res *= inv2[k][i]) %= mod;
				(ans += res * cnt) %= mod;
				las += cnt;
			}
		}
		for (int i = 1; i < m; ++i)
		{
			for (int j = min(tot, i - 1), las = 0; j >= 1; --j)
			{
				int cnt = (((1 << (m - j + 1)) - 1) - p[j]) / (1 << (m - i)) - las;
				ll res = times * ((1 << (m - i)) - 1) % mod;
				for (int k = j + 1; k < i; ++k)
					(res *= inv1[m - k][m - i]) %= mod;
				for (int k = j; k >= 1; --k)
					(res *= inv2[k][i + 1]) %= mod;
				(ans += res * cnt) %= mod;
				las += cnt;
			}
		}
		cout << ans << '\n';
	}
}
signed main()
{
//	freopen("project.in", "r", stdin);
//	freopen("project.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	int T = 1;
	cin >> T;
	init();
	while (T--)
		work();
	return 0;
}
