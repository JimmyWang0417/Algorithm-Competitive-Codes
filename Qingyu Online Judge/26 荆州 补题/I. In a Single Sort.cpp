#include <bits/stdc++.h>
using namespace std;
struct Main
{
    int n, m;
    string s;
    Main()
    {
        cin >> n >> m;
        cin >> s;
        vector<int> p, q;
        for (int i = 0; i < n; ++i)
            if (s[i] == '0')
                p.emplace_back(i);
            else
                q.emplace_back(i);
        reverse(p.begin(), p.end());
        vector<int> a;
        int cnt0 = 0, cnt1 = 0;
        for (int i = 0, j = 0, k = 0; i < m; ++i)
        {
            if (((i & 1) && j < (int)p.size()) || (k == (int)q.size()))
            {
                a.emplace_back(p[j++]);
                cnt0++;
            }
            else
            {
                a.emplace_back(q[k++]);
                cnt1++;
            }
        }
        string t = s;
        sort(a.begin(), a.end());
        for (int i = 0; i < cnt0; ++i)
            t[a[i]] = '0';
        for (int i = cnt0; i < cnt0 + cnt1; ++i)
            t[a[i]] = '1';
        cout << t << '\n';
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