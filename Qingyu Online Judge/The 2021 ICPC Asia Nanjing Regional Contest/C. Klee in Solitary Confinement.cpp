#include <bits/stdc++.h>
using namespace std;
using i64 = int64_t;
constexpr int M = 2e6;
struct Main
{
    int n, k;
    vector<int> a;
    Main()
    {
        cin >> n >> k;
        a.resize(n);
        array<int, 2 * M + 1> A{}, B{};
        int res = 0;
        for (auto &i : a)
        {
            cin >> i;
            res = max(res, ++A[i + M]);
        }
        for (int i = 0; i < n; ++i)
        {
            B[a[i] + M + k]++;
            if (B[a[i] + M] > 0)
                B[a[i] + M]--;
            res = max(res, A[a[i] + M + k] + B[a[i] + M + k]);
            // cout << A[a[i] + M + k] << ' ' << B[a[i] + M + k] << '\n';
        }
        cout << res << '\n';
    }
};
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    int T = 1;
    // cin >> T;
    while (T--)
        Main();
    return 0;
}