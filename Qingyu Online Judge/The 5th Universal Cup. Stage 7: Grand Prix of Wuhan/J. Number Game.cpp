#include <bits/stdc++.h>
#include <cassert>
using namespace std;

// #define LOCAL
#ifdef LOCAL
#define dbg(...) fprintf(stderr, ##__VA_ARGS__)
#else
#define dbg(...) 42
#endif

#define all(x) (x).begin(), (x).end()
#define allr(x) (x).rbegin(), (x).rend()

using ai2 = array<int, 2>;
using LL = long long;
using PII = pair<int, int>;

struct Main
{
    int n;
    map<int, int> a, b;
    void main()
    {
        read();
        find_max();
        for (auto [x, c] : b)
            if (a[x] < c)
                return void(cout << "NO\n");
        cout << "YES\n";
    }
    void read()
    {
        cin >> n;
        for (int i = 0; i < n; ++i)
        {
            int x;
            cin >> x;
            ++a[x];
        }
        for (int i = 0; i < n; ++i)
        {
            int x;
            cin >> x;
            ++b[x];
        }
    }
    void find_max()
    {
        int sum = b[0] + b[1];
        b.erase(0);
        b.erase(1);
        vector<PII> vec{all(b)};
        sort(all(vec), [&](const PII x, const PII y) -> bool
             { return x.first - x.second < y.first - y.second; });
        for (auto [x, cnt] : vec)
        {
            if (sum + cnt >= x)
            {
                sum += cnt;
                b.erase(x);
            }
        }
    }
};

int main()
{
#ifndef LOCAL
    cin.tie(nullptr)->sync_with_stdio(false);
#endif
    int t;
    cin >> t;
    while (t--)
        Main{}.main();
    return 0;
}
