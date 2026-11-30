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
    static inline vector<int> spf;
    static inline vector<i64> inv;
    static auto init(int n)
    {
        spf.resize(n + 1);
        for (int i = 2; i <= n; ++i)
        {
            if (spf[i])
                continue;
            for (int j = i; j <= n; j += i)
                spf[j] = i;
        }
        inv.resize(n + 1);
        inv[1] = 1;
        for (int i = 2; i <= n; ++i)
            inv[i] = (-mod / i) * inv[mod % i] % mod;
        answer.resize(n + 1);
    }
    template <typename Sequence>
    auto period(const Sequence &s)
    {
        vector<int> p(s.size());
        for (int i = 1, j = 0; i < (int)p.size(); ++i)
        {
            while (j && s[i] != s[j])
                j = p[j - 1];
            if (s[i] == s[j])
                ++j;
            p[i] = j;
        }
        auto d = (int)s.size() - p.back();
        return s.size() % d ? (int)s.size() : d;
    }
    template <typename Sequence>
    static auto minRep(const Sequence &s)
    {
        int n = (int)s.size();
        int i = 0, j = 1, k = 0;
        while (i < n && j < n && k < n)
        {
            if (s[(i + k) % n] == s[(j + k) % n])
                ++k;
            else
            {
                if (s[(i + k) % n] > s[(j + k) % n])
                    i += k + 1;
                else
                    j += k + 1;
                if (i == j)
                    ++j;
                k = 0;
            }
        }
        return min(i, j);
    }
    struct SolveAnswer : vector<int>
    {
        i64 ans;
        SolveAnswer() : ans(1) {}
        auto add(int n)
        {
            while (n > 1)
            {
                int p = spf[n];
                int q = 1;
                do
                {
                    n /= p;
                    q *= p;
                    if (at(q) == 0)
                        (ans *= p) %= mod;
                    at(q)++;
                } while (spf[n] == p);
            }
        }
        auto del(int n)
        {
            while (n > 1)
            {
                int p = spf[n];
                int q = 1;
                do
                {
                    n /= p;
                    q *= p;
                    at(q)--;
                    if (at(q) == 0)
                        (ans *= inv[p]) %= mod;
                } while (spf[n] == p);
            }
        }
    };
    static inline SolveAnswer answer;
    int n;
    Main()
    {
        cin >> n;
        map<string, pair<vector<int>, int>> G;
        while (n--)
        {
            string s;
            cin >> s;
            int m = (int)s.size();
            int start = minRep(s);
            auto [it, inserted] = G.try_emplace(s.substr(start) + s.substr(0, start));
            auto &[g, peri] = it->second;
            if (inserted)
            {
                g.resize(period(it->first));
                peri = 1;
            }

            int p = (int)g.size();
            ++g[(m - start) % p];
            int nperi = period(g);
            if (peri != nperi)
            {
                answer.del(peri);
                answer.add(nperi);
                peri = nperi;
            }
            cout << (answer.ans + mod) % mod << ' ';
        }
        for (const auto &i : G)
            answer.del(i.second.second);
        cout << '\n';
    }
};
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    Main::init(1e6);
    int T = 1;
    cin >> T;
    while (T--)
        Main();
    return 0;
}
