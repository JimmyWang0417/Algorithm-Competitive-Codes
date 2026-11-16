#include <bits/stdc++.h>
using namespace std;

using LL = long long;
using i64 = int64_t;
// using PLL = pair<LL, LL>;
// #define x first
// #define y second
template <typename T>
constexpr auto ckmax(T &x, T y)
{
    if (x < y)
        x = y;
}
struct Main
{
    int n, X, Y;
    vector<int> a, b;
    vector<vector<i64>> f, g, h;
    Main()
    {
        cin >> n >> X >> Y;
        a.resize(n + 5);
        b.resize(n + 5);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];
        for (int i = 1; i <= n; ++i)
            cin >> b[i];
        f.resize(n + 5, vector<i64>(n + 5));
        g.resize(n + 5, vector<i64>(n + 5, LLONG_MAX / 2));
        h.resize(n + 5, vector<i64>(n + 5, LLONG_MAX / 2));
        for (int len = 1; len <= n; ++len)
            for (int l = 1, r; (r = l + len - 1) <= n; ++l)
            {
                f[l][r] = Y + f[l + 1][r];
                for (int k = l + 1; k <= r; ++k)
                    if (b[l] == b[k])
                        f[l][r] = min(f[l][r], f[l + 1][k - 1] + f[k][r] + (i64)(k - l) * X);
            }
        g[0][0] = 0;
        for (int i = 1; i <= n; ++i)
            g[0][i] = f[1][i];
        for (int i = 1; i <= n; ++i)
        {
            for (int j = 1; j <= n; ++j)
            {
                if (a[i] != b[j])
                    continue;
                h[i][j] = g[i - 1][j - 1] + (i64)abs(i - j) * X;
                for (int k = 1; k < j; ++k)
                {
                    if (b[k] != b[j])
                        continue;
                    h[i][j] = min(h[i][j], h[i][k] + (i64)(max(i, j) - max(i, k)) * X + f[k + 1][j - 1]);
                }
            }
            for (int j = 0; j <= n; ++j)
            {
                g[i][j] = g[i - 1][j];
                for (int k = 1; k <= j; ++k)
                    g[i][j] = min(g[i][j], h[i][k] + f[k + 1][j]);
            }
        }
        cout << g[n][n] << '\n';
    }
};

int main()
{
    // cerr << (sizeof(dp) / (1 << 20)) << endl;
#ifndef LOCAL
    cin.tie(nullptr)->sync_with_stdio(false);
#endif
    int t;
    cin >> t;
    // init();
    while (t--)
        Main();
    return 0;
}
