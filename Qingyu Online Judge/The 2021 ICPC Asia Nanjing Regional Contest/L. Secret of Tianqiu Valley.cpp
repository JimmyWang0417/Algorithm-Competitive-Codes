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
    int n;
    string s;
    vector<int> a, b;
    Main()
    {
        cin >> n >> s;
        a.resize(n), b.resize(n);
        for (int i = 0; i < n; ++i)
            a[i] = s[i] - '0';
        bool ok = false;
        for (int c = 0; c < 2 && !ok; ++c)
            for (int d = 0; d < 2; ++d)
            {
                b[0] = c;
                b[1] = d;
                for (int i = 1; i + 1 < n; ++i)
                    b[i + 1] = 1 ^ b[i] ^ b[i - 1] ^ a[i];
                if ((a[0] ^ b[n - 1] ^ b[0] ^ b[1]) != 1)
                    continue;
                if ((a[n - 1] ^ b[n - 2] ^ b[n - 1] ^ b[0]) != 1)
                    continue;
                ok = true;
                break;
            }
        if (!ok)
        {
            cout << "0\n";
            return;
        }
        set<int> se[2];
        auto operate = [&](int x)
        {
            se[0].erase(x);
            se[1].erase(x);
            if (!a[x])
                se[b[x]].insert(x);
        };
        vector<int> answer;
        auto update = [&](int x)
        {
            assert(!a[x]);
            answer.emplace_back(x);
            int y = (x + n - 1) % n, z = (x + 1) % n;
            a[x] ^= 1;
            b[x] ^= 1;
            a[y] ^= 1;
            a[z] ^= 1;
            operate(x);
            operate(y);
            operate(z);
        };
        for (int i = 0; i < n; ++i)
            operate(i);
        while (!se[0].empty() || !se[1].empty())
        {
            if (!se[1].empty())
                update(*se[1].begin());
            else
                update(*se[0].begin());
        }
        cout << answer.size() << '\n';
        for (auto i : answer)
            cout << i + 1 << ' ';
        cout << '\n';
        for (int i = 0; i < n; ++i)
            assert(a[i]);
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
