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
enum State
{
    AB,
    AC,
    CB
};
// A -> B, B -> C, C -> A
struct Main
{
    int n, root;
    vector<vector<int>> G;
    vector<bool> f0, f;
    vector<bool> flip;
    vector<State> state;
    auto dfs1(int u, int _fa) -> void
    {
        bool skip = 1, take = 1;
        for (auto v : G[u])
        {
            if (v == _fa)
                continue;
            dfs1(v, u);
            skip = skip & f[v];
            take = take & f0[v];
        }
        f0[u] = skip, f[u] = skip ^ take;
    }
    auto dfs2(int u, int _fa) -> void
    {
        if (G[u].size() == 1)
        {
            state[u] = AC;
            return;
        }
        bool all_ac = true, all_cb = true;
        for (auto v : G[u])
        {
            if (v == _fa)
                continue;
            dfs2(v, u);
            all_ac &= (state[v] == AC);
            all_cb &= (state[v] == CB);
        }
        if (u == root)
        {
            if (all_ac || all_cb)
                flip[G[u].front()] = flip[G[u].front()] ^ 1;
        }
        else if (all_ac)
        {
            state[u] = AB;
            flip[u] = flip[u] ^ 1;
        }
        else if (all_cb)
            state[u] = AC;
        else
        {
            state[u] = CB;
            flip[u] = flip[u] ^ 1;
        }
    }
    auto dfs3(int u, int _fa) -> void
    {
        for (auto v : G[u])
        {
            if (v == _fa)
                continue;
            flip[v] = flip[v] ^ flip[u];
            dfs3(v, u);
        }
    }
    Main()
    {
        cin >> n;
        G.resize(n + 5);
        for (int i = 1; i < n; ++i)
        {
            int u, v;
            cin >> u >> v;
            G[u].emplace_back(v);
            G[v].emplace_back(u);
        }
        if (n == 2)
        {
            cout << "1\n2 1 2\n";
            return;
        }
        for (root = 1; G[root].size() == 1; ++root)
            ;
        f0.resize(n + 5), f.resize(n + 5);
        dfs1(root, 0);
        if (f[root])
        {
            cout << "1\n";
            cout << n;
            for (int i = 1; i <= n; ++i)
                cout << ' ' << i;
            cout << '\n';
            return;
        }
        flip.resize(n + 5), state.resize(n + 5);
        dfs2(root, 0), dfs3(root, 0);
        array<vector<int>, 2> H;
        for (int i = 1; i <= n; ++i)
        {
            if (G[i].size() == 1)
            {
                H[flip[i]].emplace_back(i);
            }
            else
            {
                H[0].emplace_back(i);
                H[1].emplace_back(i);
            }
        }
        cout << "2\n";
        for (const auto &i : H)
        {
            cout << i.size();
            for (auto j : i)
                cout << ' ' << j;
            cout << '\n';
        }
    }
};
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    int T = 1;
    // cin >> T;
    while (T--)
        Main();
    return 0;
}
