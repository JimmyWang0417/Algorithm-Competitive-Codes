#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
constexpr int N = 500 + 5;
constexpr int mod = 998244353;
int n;
string s;
ll f[N][N][2], g[N][N], dp[N][N];
int C[N][N];
inline void _main()
{
	cin >> n >> s;
	for (int i = C[0][0] = 1; i <= n; ++i)
		for (int j = C[i][0] = 1; j <= i; ++j)
			C[i][j] = (C[i - 1][j] + C[i - 1][j - 1]) % mod;
	f[1][0][1] = f[n + 1][n][1] = 1;
	for (int i = 1; i <= n; ++i)
	{
		f[i][i][0] = 1;
		if(i == n && s[i - 1] == 'R') 
			f[i][i][1] = 1;
		if(i == 1 && s[i - 1] == 'L') 
			f[i][i][1] = 1;
	}
	for (int len = 2; len <= n; ++len)
		for (int l = 1, r; (r = l + len - 1) <= n; ++l)
		{
			if (s[l - 1] == 'R')
			{
				(f[l][r][0] += f[l + 1][r][0]) %= mod;
				(f[l][r][1] += f[l + 1][r][1]) %= mod;
			}
			if (s[r - 1] == 'L')
			{
				(f[l][r][0] += f[l][r - 1][0]) %= mod;
				(f[l][r][1] += f[l][r - 1][1]) %= mod;
			}
		}
	for (int i = 1; i <= n + 1; ++i)
		for (int j = 0; j <= n; ++j)
			g[i][j] = (f[i][j][0] * (j - i + 1) + f[i][j][1]) % mod;
	dp[0][0] = 1;
	for (int i = 1; i <= n; ++i)
		for (int j = 1; j <= i; ++j)
			for (int k = 0; k * 2 - 1 < j; ++k)
			{
				if (s[j - 1] == 'R')
					(dp[i][k + 1] += dp[j - 1][k] * C[i][j - 1] % mod * g[j + 1][i]) %= mod;
				if (s[i - 1] == 'L')
					(dp[i][k + 1] += dp[j - 1][k] * C[i][j - 1] % mod * g[j][i - 1]) %= mod;
			}
	for (int i = 1; i <= n; ++i)
		cout << dp[n][i] << ' ';
	cout << '\n';
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	int test = 1;
//	cin >> test;
	while (test--)
		_main();
	return 0;
}
