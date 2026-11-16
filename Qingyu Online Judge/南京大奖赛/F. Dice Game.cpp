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
// i64 dp[17][17][17][17][17][17] = {};
// auto init()
// {
//     for (int a = 0; a <= 15; ++a)
//         for (int b = 0; b <= 15; ++b)
//             for (int c = 0; c <= 15; ++c)
//                 for (int d = 0; d <= 15; ++d)
//                     for (int e = 0; e <= 15; ++e)
//                         for (int f = 0; f <= 15; ++f)
//                         {
//                             auto &res = dp[a][b][c][d][e][f];
//                             if (a >= 1)
//                                 ckmax(res, dp[a - 1][b][c][d][e][f] + 100);
//                             if (e >= 1)
//                                 ckmax(res, dp[a][b][c][d][e - 1][f] + 50);
//                             if (a >= 1 && b >= 1 && c >= 1 && d >= 1 && e >= 1)
//                                 ckmax(res, dp[a - 1][b - 1][c - 1][d - 1][e - 1][f] + 500);
//                             if (b >= 1 && c >= 1 && d >= 1 && e >= 1 && f >= 1)
//                                 ckmax(res, dp[a][b - 1][c - 1][d - 1][e - 1][f - 1] + 750);
//                             if (a >= 1 && b >= 1 && c >= 1 && d >= 1 && e >= 1 && f >= 1)
//                                 ckmax(res, dp[a - 1][b - 1][c - 1][d - 1][e - 1][f - 1] + 1500);
//                             if (a >= 3)
//                                 ckmax(res, dp[a - 3][b][c][d][e][f] + 1000);
//                             if (b >= 3)
//                                 ckmax(res, dp[a][b - 3][c][d][e][f] + 200);
//                             if (c >= 3)
//                                 ckmax(res, dp[a][b][c - 3][d][e][f] + 300);
//                             if (d >= 3)
//                                 ckmax(res, dp[a][b][c][d - 3][e][f] + 400);
//                             if (e >= 3)
//                                 ckmax(res, dp[a][b][c][d][e - 3][f] + 500);
//                             if (f >= 3)
//                                 ckmax(res, dp[a][b][c][d][e][f - 3] + 600);
//                         }
// }
struct Main
{
    Main()
    {
        int a, b, c, d, e, f;
        cin >> a >> b >> c >> d >> e >> f;
        i64 ans = 0;
        int A = min({a, b, c, d, e, f});
        for (int i = max(A - 10, 0); i <= A; ++i)
        {
            int B = min({b - i, c - i, d - i, e - i, f - i});
            for (int j = max(B - 10, 0); j <= B; ++j)
            {
                int C = min({a - i, b - i - j, c - i - j, d - i - j, e - i - j});
                for (int k = 0; k <= C && k <= 2; ++k)
                {
                    int _a = a - i - k,
                        _b = b - i - j - k,
                        _c = c - i - j - k,
                        _d = d - i - j - k,
                        _e = e - i - j - k,
                        _f = f - i - j;
                    auto calc = [](int x, i64 X, i64 Y) -> i64
                    {
                        return (i64)x / 3 * X + (i64)x % 3 * Y;
                    };
                    // i64 res = i * 1500ll;
                    // res += j * 750ll;
                    // res += k * 500ll;
                    ans = max(ans, (i64)(i * (i64)1500 +
                                         j * (i64)750 +
                                         k * (i64)500 +
                                         calc(_a, 1000, 100) +
                                         calc(_b, 200, 0) +
                                         calc(_c, 300, 0) +
                                         calc(_d, 400, 0) +
                                         calc(_e, 500, 50) +
                                         calc(_f, 600, 0)));
                }
            }
        }
        cout << ans << '\n';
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
