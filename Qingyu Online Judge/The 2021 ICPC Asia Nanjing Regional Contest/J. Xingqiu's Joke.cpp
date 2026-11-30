#include <bits/stdc++.h>
using namespace std;
using i64 = int64_t;
struct Main
{
    unordered_map<i64, int> mp;
    vector<int> p;
    auto dfs(int a, int c)
    {
        if (a == 1)
            return 0;
        if (c == 1)
            return a - 1;
        i64 fuck = a * (i64)1e9 + c;
        if (mp.find(fuck) != mp.end())
            return mp[fuck];
        int &res = mp[fuck] = a - 1;
        for (auto q : p)
            if (c % q == 0)
                res = min({res,
                           a % q + 1 + dfs(a / q, c / q),
                           q - a % q + 1 + dfs(a / q + 1, c / q)});
        return res;
    }
    Main()
    {
        int a, b;
        cin >> a >> b;
        if (a > b)
            swap(a, b);
        {
            int c = b - a;
            for (int i = 2; i * i <= c; ++i)
                if (c % i == 0)
                {
                    p.emplace_back(i);
                    while (c % i == 0)
                        c /= i;
                }
            if (c > 1)
                p.emplace_back(c);
        }
        cout << dfs(a, b - a) << '\n';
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