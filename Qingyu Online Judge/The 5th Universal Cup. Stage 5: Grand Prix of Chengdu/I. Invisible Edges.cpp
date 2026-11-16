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
struct Send
{
    int n, m;
    vector<vector<int>> G;
    vector<int> dfn;
    int dfstime = 0;
    auto dfs(int u, int _fa) -> void
    {
        dfn[u] = ++dfstime;
        for (auto v : G[u])
        {
            if (v == _fa)
                continue;
            dfs(v, u);
        }
        ++dfstime;
    }
    Send()
    {
        cin >> n >> m;
        G.resize(n + 5);
        for (int i = 0; i < m; ++i)
        {
            int u, v;
            cin >> u >> v;
            G[u].emplace_back(v);
            G[v].emplace_back(u);
        }
        dfn.resize(n + 5);
        for (int i = 1; i <= n; ++i)
        {
            if (dfn[i])
                continue;
            dfs(i, 0);
        }
        for (int i = 1; i <= n; ++i)
            cout << dfn[i] << ' ';
        cout << '\n';
    }
};
struct Receive
{
    int n;
    vector<int> fa;
    vector<int> p, dfn;
    Receive()
    {
        cin >> n;
        p.resize(2 * n + 5), dfn.resize(n + 5);
        fa.resize(n + 5);
        for (int i = 1; i <= n; ++i)
            cin >> dfn[i];
        for (int i = 1; i <= n; ++i)
            p[dfn[i]] = i;
        stack<int> st;
        vector<pair<int, int>> edges;
        for (int i = 1; i <= 2 * n; ++i)
        {
            if (p[i])
            {
                if (!st.empty())
                    edges.emplace_back(st.top(), p[i]);
                st.push(p[i]);
            }
            else
                st.pop();
        }
        cout << edges.size() << '\n';
        for (auto [x, y] : edges)
            cout << x << ' ' << y << '\n';
    }
};
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    string kind;
    cin >> kind;
    int T = 1;
    cin >> T;
    while (T--)
        if (kind == "cat")
            Send();
        else
            Receive();
    return 0;
}
