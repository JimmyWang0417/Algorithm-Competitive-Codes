#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/priority_queue.hpp>
using namespace std;
typedef int64_t i64;
typedef uint64_t u64;
typedef __int128_t i128;
typedef __uint128_t u128;
typedef __float80 f80;
typedef __float128 f128;
constexpr int mod = 998244353;
struct Main
{
    int n, m, r;
    vector<int> a;
    auto check(int g, int t)
    {
        while (t && g % m == 0)
            g /= m, --t;
        return !t;
    }
    auto read()
    {
        int x = 0;
        for (int j = 0; j < m; ++j)
            if (!(cin >> x) || x == -1)
                exit(0);
        return x;
    }
    auto Alice(int g)
    {
        cout << "Alice" << endl;
        int d = 1;
        while (g % m == 0)
            g /= m, d *= m;
        for (int i = n; i >= 1; --i)
            a[i] = (a[i] - a[1]) / d;

        int p = 2;
        while (a[p] % m == 0)
            ++p;
        vector<int> b;
        b.reserve(m);
        i64 sum = 0;
        for (int i = 2; int(b.size()) < m - 1; ++i)
            if (i != p)
                b.push_back(i), sum += a[i];
        // 1 和 p 两项的余数不同，选一个让首手的差值和不被 m 整除。
        p = sum % m == 0 ? p : 1;
        b.insert(lower_bound(b.begin(), b.end(), p), p);

        int len = n;
        for (int i = 0; i < r; ++i)
        {
            for (int x : b)
                cout << x << ' ';
            cout << endl;
            len -= m - 1;
            bool take = read() == len;
            len -= m - 1;

            // Bob 取到新数时继续追踪末尾，否则追踪倒数第二项。
            if (i == 0)
                iota(b.begin(), b.end(), 1);
            b.back() = take ? len : len - 1;
        }
    }
    auto Bob()
    {
        cout << "Bob" << endl;
        for (int i = 0; i < r; ++i)
        {
            read();
            for (int j = 1; j <= m; ++j)
                cout << j << ' ';
            cout << endl;
        }
    }
    Main()
    {
        cin >> n >> m;
        a.resize(n + 5);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];
        int g = 0;
        for (int i = 2; i <= n; ++i)
            g = __gcd(g, a[i] - a[1]);
        r = (n - 1) / 2 / (m - 1);
        if (check(g, r + 1))
            Bob();
        else
            Alice(g);
        {
            int ans;
            cin >> ans;
            assert(ans == 1);
        }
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
