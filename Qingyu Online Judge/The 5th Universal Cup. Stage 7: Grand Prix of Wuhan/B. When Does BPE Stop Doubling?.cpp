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

using LL = long long;
using PII = pair<int, int>;

struct Main
{
    int n;
    vector<string> a;
    void main()
    {
        read();
        const int len_max = [&]() -> int
        {
            int res = 0;
            for (const auto &s : a)
                res = max(res, int(s.size()));
            return res;
        }();
        for (int b = max(0, len_max - 40); b <= len_max; ++b)
            if (work(b))
                return;
        cout << "-1\n";
    }
    void read()
    {
        cin >> n;
        a.assign(n, "");
        for (auto &s : a)
        {
            cin >> s;
            reverse(all(s));
        }
    }
    bool work(const int pivot) // current is (pivot+1)'s round
    {
        dbg("pivot = %d\n", pivot);
        map<PII, LL> mp{};
        for (const auto &s : a)
        {
            int last = -1;
            for (int i = 0; i < min(pivot, int(s.size())); ++i)
            {
                if (s[i] == '0')
                    continue;
                if (last != -1)
                {
                    ++mp[{i, last}];
                    dbg("\ts = %s (%d, %d) += 1\n", s.data(), i, last);
                }
                last = i;
            }
            if (pivot < int(s.size()))
            {
                LL cnt_pivot = 0;
                for (int i = int(s.size()) - 1; i >= pivot; --i)
                {
                    cnt_pivot <<= 1;
                    if (s[i] == '1')
                        ++cnt_pivot;
                }
                if (last != -1)
                {
                    ++mp[{pivot, last}];
                    dbg("\ts = %s (%d, %d) += 1\n", s.data(), pivot, last);
                }
                mp[{pivot, pivot}] += cnt_pivot - 1;
                dbg("\ts = %s (%d, %d) += %lld\n", s.data(), pivot, pivot, cnt_pivot - 1);
            }
        }
        PII x_choose = {};
        LL cnt_choose = -1;
        for (auto [x, cnt] : mp)
        {
            if (cnt > cnt_choose)
            {
                x_choose = x, cnt_choose = cnt;
            }
        }
        dbg("pivot=%d x=(%d, %d) cnt=%lld\n",
            pivot, x_choose.first, x_choose.second, cnt_choose);
        if (x_choose.first == x_choose.second)
            return 0;
        cout << pivot << " "
             << x_choose.first << " "
             << x_choose.second << " "
             << cnt_choose << "\n";
        return 1;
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
}
