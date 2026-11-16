#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
constexpr int N = 3000 + 5;
constexpr int mod = 1e9 + 7;
int n, m;
ll dp[N][N][3];
inline void _main()
{
	int ed = 0;
	string str;
	cin >> str >> n >> m;
	for (int i = 0; i < (int)str.length(); ++i)
	{
		dp[0][i % m][0] += str[i];
		if (str[i] == '\'')
			dp[0][i % m][1]++;
		else
			dp[0][i % m][2]++;
	}
	ed = ((int)str.length() - 1) % m;
	for (int i = 1; i <= n; ++i)
	{
		for (int j = 0; j < m; ++j)
		{
			(dp[i][(j * 5 + 0) % m][0] += (dp[i - 1][j][1] + dp[i - 1][j][2]) * ' ') %= mod;
			(dp[i][(j * 5 + 0) % m][2] += dp[i - 1][j][1] + dp[i - 1][j][2]) %= mod;
			
			(dp[i][(j * 5 + 1) % m][0] += dp[i - 1][j][1] * '\"' + dp[i - 1][j][2] * '\'') %= mod;
			(dp[i][(j * 5 + 1) % m][1] += dp[i - 1][j][2]) %= mod;
			(dp[i][(j * 5 + 1) % m][2] += dp[i - 1][j][1]) %= mod;
			
			(dp[i][(j * 5 + 2) % m][0] += dp[i - 1][j][0]) %= mod;
			(dp[i][(j * 5 + 2) % m][1] += dp[i - 1][j][1]) %= mod;
			(dp[i][(j * 5 + 2) % m][2] += dp[i - 1][j][2]) %= mod;
			
			(dp[i][(j * 5 + 3) % m][0] += dp[i - 1][j][1] * '\"' + dp[i - 1][j][2] * '\'') %= mod;
			(dp[i][(j * 5 + 3) % m][1] += dp[i - 1][j][2]) %= mod;
			(dp[i][(j * 5 + 3) % m][2] += dp[i - 1][j][1]) %= mod;
			
			(dp[i][(j * 5 + 4) % m][0] += (dp[i - 1][j][1] + dp[i - 1][j][2]) * ',') %= mod;
			(dp[i][(j * 5 + 4) % m][2] += dp[i - 1][j][1] + dp[i - 1][j][2]) %= mod;
		}
		(dp[i][0][0] += '[' - ' ') %= mod;
		(dp[i][ed = (ed * 5 + 4) % m][0] += ']' - ',') %= mod;
	}
	for (int i = 0; i < m; ++i)
		cout << dp[n][i][0] << ' ';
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
