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
constexpr int mod = 1e9 + 7;
template <typename T = int>
constexpr auto quickpow(i64 a, T b = mod - 2)
{
    i64 res = 1;
    while (b)
    {
        if (b & 1)
            (res *= a) %= mod;
        (a *= a) %= mod;
        b >>= 1;
    }
    return res;
}
namespace interactive
{
    auto ask(int x, int y)
    {
        cout << "? " << x << ' ' << y << endl;
        int c;
        cin >> c;
        return c;
    }
    auto answer(const vector<int> &p)
    {
        cout << '!';
        for (auto i : p)
            cout << ' ' << i;
        cout << endl;
    }
}
namespace localization
{
    int n;
    mt19937 rnd((unsigned)time(0));
    vector<int> p;
    auto init()
    {
        cin >> n;
        p.resize(n + 5);
        for (int i = 1; i <= n; ++i)
            p[i] = uniform_int_distribution<>(0, 2)(rnd);
        for (int i = 1; i <= n; ++i)
            cerr << p[i] << ' ';
        cerr << endl;
    }
    auto ask(int x, int y)
    {
        return p[x] > p[y];
    }
    auto answer(const vector<int> &ans)
    {
        assert(ans.size() == n);
        for (int i = 0; i + 1 < (int)ans.size(); ++i)
            assert(p[ans[i]] <= p[ans[i + 1]]);
        cerr << "PASS" << endl;
    }
}
using namespace interactive;
// using namespace localization;
struct Main
{
    int n;
    Main()
    {
        // init();
        cin >> n;
        deque<int> A, B;
        for (int i = 1; i <= n; ++i)
        {
            if (A.empty())
                A.push_back(i);
            else if (ask(A.back(), i))
                A.push_front(i);
            else
                A.push_back(i);
        }
        int M = A.back();
        // cerr << A.size() << endl;
        // for (auto i : A)
        //     cerr << i << ' ';
        // cerr << '\n';
        A.pop_back();
        for (auto i : A)
        {
            if (B.empty())
                B.push_back(i);
            else if (ask(i, B.front()))
                B.push_back(i);
            else
                B.push_front(i);
        }
        vector<int> p;
        for (auto i : B)
            p.push_back(i);
        p.push_back(M);
        // for (auto i : p)
        //     cerr << i << ' ';
        // cerr << endl;
        answer(p);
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
