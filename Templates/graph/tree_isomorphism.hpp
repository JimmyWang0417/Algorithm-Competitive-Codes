struct TreeIso
{
    map<vector<int>, int> mp;
    auto build(const vector<vector<int>> &G, int rt)
    {
        int n = (int)G.size();
        vector<int> fa(n, -1), q{rt}, id(n);
        for (int i = 0; i < (int)q.size(); ++i)
        {
            int u = q[i], _fa = fa[u];
            for (int v : G[u])
            {
                if (v == _fa)
                    continue;
                fa[v] = u, q.emplace_back(v);
            }
        }
        vector<int> a;
        for (int i = (int)q.size() - 1; i >= 0; --i)
        {
            int u = q[i], _fa = fa[u];
            a.clear();
            for (int v : G[u])
            {
                if (v == _fa)
                    continue;
                a.emplace_back(id[v]);
            }
            sort(a.begin(), a.end());
            id[u] = mp.try_emplace(a, (int)mp.size()).first->second;
        }
        return id;
    }
};
