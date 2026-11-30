struct TreeHash
{
    static constexpr u64 mod = (1ull << 61) - 1;
    u64 x, y;
    static auto rnd() -> u64
    {
        random_device rd;
        return uniform_int_distribution<u64>(0, mod - 1)(rd);
    }
    TreeHash(u64 _x = rnd(), u64 _y = rnd()) : x(_x % mod), y(_y % mod) {}
    auto dfs(const vector<vector<int>> &G, vector<u64> &h, int u, int _fa) const -> void
    {
        u64 res = 1;
        bool leaf = true;
        for (int v : G[u])
        {
            if (v == _fa)
                continue;
            dfs(G, h, v, u);
            leaf = false;
            res = (u128)res * h[v] % mod;
        }
        h[u] = leaf ? x : (res + y) % mod;
    }
    auto build(const vector<vector<int>> &G, int rt) const
    {
        vector<u64> h(G.size());
        dfs(G, h, rt, -1);
        return h;
    }
};
