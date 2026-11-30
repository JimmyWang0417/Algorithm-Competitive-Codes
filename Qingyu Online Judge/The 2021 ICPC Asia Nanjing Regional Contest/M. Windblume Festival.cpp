#include <bits/stdc++.h>
using namespace std;
using i64 = int64_t;
struct Main
{
    int n;
    vector<int> a;
    vector<i64> b;
    Main()
    {
        cin >> n;
        a.resize(n);
        i64 sum = 0;
        for (auto &i : a)
        {
            cin >> i;
            sum += abs(i);
        }
        if (n == 1)
        {
            cout << a.front() << '\n';
            return;
        }
        i64 ans = LLONG_MIN;
        for (int i = 0; i < n; ++i)
        {
            int u = a[i], v = a[(i + 1) % n];
            ans = max(ans, sum - abs(u) - abs(v) + u - v);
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