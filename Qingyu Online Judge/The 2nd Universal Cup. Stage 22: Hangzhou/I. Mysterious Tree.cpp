#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
constexpr int N = 1e6 + 5;
int n;
inline bool check(int x, int y)
{
	cout << "? " << x << ' ' << y << endl;
	cout.flush();
	bool f;
	cin >> f;
	return f;
}
inline void work()
{
	cin >> n;
	for (int i = 1; i < n; i += 2)
	{
		if (check(i, i + 1))
		{
			int x = (i == 1) ? 3 : 1;
			if ((check(i, x) && check(i, x + 1)) || (check(i + 1, x) && check(i + 1, x + 1)))
				cout << "! 2" << endl;
			else
				cout << "! 1" << endl;
			return;
		}
	}
	
	if (n & 1)
	{
		if (check(n, 1) && check(n, 2) && check(n, 3))
			cout << "! 2" << endl;
		else
			cout << "! 1" << endl;
	}
	else
		cout << "! 1" << endl;
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	int T;
	cin >> T;
	while (T--)
		work();
    return 0;
}
