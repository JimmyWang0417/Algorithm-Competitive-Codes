#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
constexpr int N = 505;
int n, k;
int a[N * N];
constexpr int mod1 = 1e9 + 7;
constexpr int mod2 = 1e9 + 9;
pair<int, int> b[N];
unordered_map<int, int> mp;
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> n >> k;
	for (int i = 1; i <= n; ++i)
	{
		string s;
		cin >> s;
		for (int j = 0; j < (int)s.length(); ++j)
			a[(s.length() - j - 1) % k] += s[j] - '0';
		int add = 0;
		do
			for (int j = 0; j < k; ++j)
			{
				a[j] += add;
				add = a[j] / 10;
				a[j] %= 10;
			}
		while (add);
		int x1 = 0, x2 = 0;
		for (int j = k - 1; j >= 0; --j)
		{
			x1 = ((ll)x1 * 10 + a[j]) % mod1;
			x2 = ((ll)x2 * 10 + a[j]) % mod2;
			a[j] = 0;
		}
		b[i] = {x1, x2};
	}
	int m1 = 0, m2 = 0;
	for (int i = 0; i < k; ++i)
	{
		m1 = ((ll)m1 * 10 + 9) % mod1;
		m2 = ((ll)m2 * 10 + 9) % mod2;
	}
	int mm1 = (int)(((ll)m1 + m1) % mod1), mmm1 = (int)(((ll)mm1 + m1) % mod1);
	int mm2 = (int)(((ll)m2 + m2) % mod2), mmm2 = (int)(((ll)mm2 + m2) % mod2);
	int ans = 0;
	for (int i = 1; i <= n; ++i)
		for (int j = i; j <= n; ++j)
			for (int t = j; t <= n; ++t)
			{
				int z1 = (int)(((ll)b[i].first + b[j].first + b[t].first) % mod1);
				int z2 = (int)(((ll)b[i].second + b[j].second + b[t].second) % mod2);
				if ((z1 == 0 && z2 == 0) || (z1 == m1 && z2 == m2) || (z1 == mm1 && z2 == mm2) || (z1 == mmm1 && z2 == mmm2))
					++ans;
			}
	cout << ans << '\n';
	return 0;
}
