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
namespace local
{
    vector<int> ans;
    set<pair<int, int>> se;
    auto init()
    {
        int n;
        cin >> n;
        ans.resize(n);
        for (auto &i : ans)
            cin >> i;
        for (int i = 0; i + 1 < (int)ans.size(); ++i)
            se.emplace(ans[i], ans[i + 1]);
    }
    auto ask(const vector<int> &p)
    {
        string res;
        for (int i = 0; i + 1 < (int)p.size(); ++i)
            res.push_back('0' + (se.find(pair{p[i], p[i + 1]}) != se.end()));
        return res;
    }
    auto answer(const vector<int> &p)
    {
        if (p == ans)
            cerr << "YES" << endl;
        else
            cerr << "NO" << endl;
        return;
    }
}
namespace interator
{
    auto ask(const vector<int> &p)
    {
        cout << '?';
        for (auto i : p)
            cout << ' ' << i;
        cout << endl;
        string s;
        cin >> s;
        return s;
    }
    auto answer(const vector<int> &p)
    {
        cout << '!';
        for (auto i : p)
            cout << ' ' << i;
        cout << endl;
    }
}
using namespace interator;
struct Main
{
    int n;
    vector<vector<int>> a;
    auto recover()
    {
        vector<int> out(n + 1), in(n + 1);
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j)
                if (a[i][j] == 1)
                    out[i] = j, in[j] = i;
        vector<vector<int>> chain;
        for (int i = 1; i <= n; ++i)
            if (!in[i])
            {
                vector<int> cur;
                for (int u = i; u; u = out[u])
                    cur.emplace_back(u);
                chain.emplace_back(cur);
            }
        int c = (int)chain.size();
        vector<vector<int>> opt(c);
        for (int i = 0; i < c; ++i)
            for (int j = 0; j < c; ++j)
                if (i != j && a[chain[i].back()][chain[j][0]] == -1)
                    opt[i].emplace_back(j);
        vector<vector<int>> res;
        vector<int> path;
        vector<char> used(c);
        function<void()> dfs = [&]()
        {
            if ((int)path.size() == c)
            {
                vector<int> seq;
                for (int id : path)
                    seq.insert(seq.end(), chain[id].begin(), chain[id].end());
                res.emplace_back(seq);
                return;
            }
            if (path.empty())
            {
                for (int j = 0; j < c; ++j)
                {
                    used[j] = 1;
                    path.emplace_back(j);
                    dfs();
                    path.pop_back();
                    used[j] = 0;
                }
                return;
            }
            for (int j : opt[path.back()])
                if (!used[j])
                {
                    used[j] = 1;
                    path.emplace_back(j);
                    dfs();
                    path.pop_back();
                    used[j] = 0;
                }
        };
        dfs();
        return res;
    }
    Main()
    {
        cin >> n;
        vector<vector<int>> p;
        if (n % 2 == 0)
        {
            if (n >= 4)
            {
                int m = n - 2;
                vector<int> body{1, 2};
                for (int i = 2, l = 3, r = m; i < m; ++i)
                    body.emplace_back((i & 1) ? l++ : r--);
                for (int k = 0; k < m; ++k)
                {
                    vector<int> r{n - 1};
                    for (int x : body)
                        r.emplace_back((x - 1 + k) % m + 1);
                    r.emplace_back(n);
                    p.emplace_back(r);
                }
            }
        }
        else
        {
            vector<int> q{n, 1, 2};
            for (int i = 2, l = 3, r = n - 1; i < n - 1; ++i)
                q.emplace_back((i & 1) ? l++ : r--);
            for (int i = 0; i < n - 1; ++i)
            {
                vector<int> r = q;
                for (auto &j : r)
                    if (j < n)
                        j = (j - 1 + i) % (n - 1) + 1;
                p.emplace_back(r);
            }
        }
        a.assign(n + 1, vector<int>(n + 1, -1));
        for (int i = 1; i <= n; ++i)
            a[i][i] = 0;
        for (const auto &q : p)
        {
            auto c = ask(q);
            for (int i = 0; i + 1 < (int)q.size(); ++i)
                a[q[i]][q[i + 1]] = c[i] - '0';
        }
        auto cand = recover();
        if ((int)cand.size() == 1)
        {
            answer(cand[0]);
            return;
        }
        auto s = ask(cand[0]);
        for (const auto &cur : cand)
        {
            vector<int> pos(n + 1);
            for (int i = 0; i < n; ++i)
                pos[cur[i]] = i;
            bool ok = true;
            for (int i = 0; i + 1 < n; ++i)
            {
                bool bit = pos[cand[0][i + 1]] == pos[cand[0][i]] + 1;
                if (bit != (s[i] == '1'))
                    ok = false;
            }
            if (ok)
            {
                answer(cur);
                return;
            }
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