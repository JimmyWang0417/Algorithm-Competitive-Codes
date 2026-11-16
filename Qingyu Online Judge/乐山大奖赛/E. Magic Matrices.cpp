#include <bits/stdc++.h>
#include <cassert>
using namespace std;
// #define LOCAL
#ifdef LOCAL
#define dbg(...) fprintf(stderr, ##__VA_ARGS__)
#else
#define dbg(...) 42
#endif
using LL = long long;
using ai2 = array<int, 2>;
using ai3 = array<int, 3>;
#define all(x) (x).begin(), (x).end()
mt19937_64 rng(42);
struct Main
{
    int n;
    vector<int> a;
    vector<vector<int>> bias;
    vector<vector<int>> ans;
    vector<char> vis;
    set<int> unvis;
    void main()
    {
        read();
        ans.assign(n, vector<int>(n, 0));
        work();
        fill_ans();
        ans[0] = a;
        {
            int x = 0;
            for (int i = 1; i < n; ++i)
            {
                for (int j = 0; j < n; ++j)
                {
                    if (bias[i][j] == 0)
                    {
                        while (x < n * n && vis[x + 1])
                            ++x;
                        ++x;
                        assert(x <= n * n && vis[x] == 0);
                        vis[x] = 1;
                        unvis.erase(x);
                        ans[i][j] = x;
                    }
                }
            }
        }
        for (int i = 0; i < n; ++i)
        {
            for (int j = 0; j < n; ++j)
                cout << ans[i][j] << " \n"[j + 1 == n];
        }
        for (int i = 0; i < n; ++i)
        {
            for (int j = 0; j < n; ++j)
                cout << (ans[i][j] + bias[i][j]) << " \n"[j + 1 == n];
        }
    }
    void read()
    {
        cin >> n;
        a.assign(n, 0);
        vis.assign(n * n + 5, 0);
        for (int x = 1; x <= n * n; ++x)
        {
            unvis.insert(unvis.end(), x);
        }
        for (auto &x : a)
        {
            cin >> x;
            vis[x] = 1;
            unvis.erase(x);
        }
    }
    void work()
    {
        vector<int> b;
        b.assign(n, 0);
        const int m = n - 1;
        auto fuck = [&](int i)
        {
            for (; i <= m; i += 4)
            {
                b[i] = 1;
                b[i + 1] = -1;
                b[i + 2] = -1;
                b[i + 3] = 1;
            }
        };
        if (m % 4 == 0)
        {
            fuck(1);
        }
        else if (m % 4 == 2)
        {
            b[1] = -2, b[2] = 1, b[3] = 1, b[4] = 1, b[5] = 1, b[6] = -2;
            fuck(7);
        }
        else if (m % 4 == 3)
        {
            if (m == 3)
            {
                const int step = smallest_step();
                assert(step > 0);
                b[1] = step, b[2] = -2 * step, b[3] = step;
            }
            else
            {
                b[1] = 1, b[2] = -2, b[3] = 1;
                fuck(4);
            }
        }
        else // m % 4 == 1
        {
            if (m == 5)
            {
                b[1] = -2, b[2] = 1, b[3] = 2, b[4] = 1, b[5] = -2;
            }
            else
            {
                b[1] = -2, b[2] = 1, b[3] = 1, b[4] = -1, b[5] = 1;
                b[6] = 1, b[7] = 1, b[8] = -1, b[9] = -1;
                fuck(10);
            }
        }
        LL sum = 0, path = 0;
        for (int i = 1; i < n; ++i)
        {
            sum += 1ll * i * b[i];
            path += b[i];
        }
        assert(sum == 0);
        assert(path == 0);
        bias.assign(n, vector<int>(n, 0));
        for (int i = 1; i < n; ++i)
        {
            for (int j = 0; j < i; ++j)
            {
                bias[n - 1 - j][n - i + j] = b[i];
            }
        }
    }
    // Smallest step t such that two disjoint 3-term APs of difference t are free.
    // For n = 4 the anti-diagonals must be (t, -2t, t); t = 1 is not always available.
    int smallest_step()
    {
        const int N = n * n;
        for (int t = 1; 2 * t < N; ++t)
        {
            vector<ai3> cand;
            for (int x = 1; x + 2 * t <= N; ++x)
            {
                if (vis[x] == 0 && vis[x + t] == 0 && vis[x + 2 * t] == 0)
                    cand.push_back({x, x + t, x + 2 * t});
            }
            for (int i = 0; i < (int)cand.size(); ++i)
            {
                for (int j = i + 1; j < (int)cand.size(); ++j)
                {
                    bool overlap = false;
                    for (int p = 0; p < 3 && !overlap; ++p)
                        for (int q = 0; q < 3; ++q)
                            if (cand[i][p] == cand[j][q])
                                overlap = true;
                    if (!overlap)
                        return t;
                }
            }
        }
        return -1;
    }
    int find(int len)
    {
        assert(len == 2 || len == 3);
        if (len == 3)
        {
            for (int x = 1; x <= n * n - 2; ++x)
            {
                if (vis[x] == 0 && vis[x + 1] == 0 && vis[x + 2] == 0)
                {
                    return x;
                }
            }
            return -1;
        }
        while (unvis.size())
        {
            auto it = unvis.begin();
            const int x = *it;
            assert(vis[x] == 0);
            if (x + 1 <= n * n && vis[x + 1] == 0)
                return x;
            unvis.erase(it);
        }
        return -1;
    }
    // Prefer a broken pair {x, x + 2} (x + 1 already used), then any such pair.
    int find_gap()
    {
        for (int pass = 0; pass < 2; ++pass)
        {
            for (int x = 1; x + 2 <= n * n; ++x)
            {
                if (vis[x] || vis[x + 2])
                    continue;
                if (pass == 0 && vis[x + 1] == 0)
                    continue;
                if (pass == 1 && vis[x + 1] != 0)
                    continue;
                return x;
            }
        }
        return -1;
    }
    void erase(const int x, const int len)
    {
        for (int i = 0; i < len; ++i)
        {
            vis[x + i] = 1;
            unvis.erase(x + i);
        }
    }
    void fill_n4()
    {
        const int step = bias[n - 1][n - 1];
        assert(step > 0);
        const int N = n * n;
        vector<ai3> cand;
        for (int x = 1; x + 2 * step <= N; ++x)
        {
            if (vis[x] == 0 && vis[x + step] == 0 && vis[x + 2 * step] == 0)
                cand.push_back({x, x + step, x + 2 * step});
        }
        ai3 take[2];
        int got = 0;
        for (int i = 0; i < (int)cand.size() && got < 2; ++i)
        {
            for (int j = i + 1; j < (int)cand.size() && got < 2; ++j)
            {
                bool overlap = false;
                for (int p = 0; p < 3 && !overlap; ++p)
                    for (int q = 0; q < 3; ++q)
                        if (cand[i][p] == cand[j][q])
                            overlap = true;
                if (!overlap)
                {
                    take[0] = cand[i];
                    take[1] = cand[j];
                    got = 2;
                }
            }
        }
        assert(got == 2);
        vector<ai2> pos, neg2;
        for (int i = 0; i < n; ++i)
        {
            for (int j = 0; j < n; ++j)
            {
                if (bias[i][j] == 0)
                    continue;
                if (bias[i][j] == step)
                    pos.push_back({i, j});
                else if (bias[i][j] == -2 * step)
                    neg2.push_back({i, j});
                else
                    assert(false);
            }
        }
        assert(pos.size() == 4 && neg2.size() == 2);
        for (int z = 0; z < 2; ++z)
        {
            {
                const auto [r, c] = neg2.back();
                neg2.pop_back();
                ans[r][c] = take[z][2];
            }
            for (int t = 0; t < 2; ++t)
            {
                const auto [r, c] = pos.back();
                pos.pop_back();
                ans[r][c] = take[z][t];
            }
            for (int t = 0; t < 3; ++t)
            {
                vis[take[z][t]] = 1;
                unvis.erase(take[z][t]);
            }
        }
    }
    void fill_ans()
    {
        if (n == 4)
        {
            fill_n4();
            return;
        }
        assert(bias[n - 1][n - 1] == -2 || abs(bias[n - 1][n - 1]) == 1);
        vector<ai2> pos, neg, neg2, pos2;
        for (int i = 0; i < n; ++i)
        {
            for (int j = 0; j < n; ++j)
            {
                if (bias[i][j] == 0)
                    continue;
                assert(bias[i][j] == -2 || bias[i][j] == 2 || abs(bias[i][j]) == 1);
                if (bias[i][j] == 1)
                    pos.push_back({i, j});
                else if (bias[i][j] == -1)
                    neg.push_back({i, j});
                else if (bias[i][j] == -2)
                    neg2.push_back({i, j});
                else
                    pos2.push_back({i, j});
            }
        }
        while (pos2.size())
        {
            const int x = find_gap();
            assert(x != -1);
            erase(x, 1);
            erase(x + 2, 1);
            {
                const auto [j, k] = pos2.back();
                pos2.pop_back();
                ans[j][k] = x;
            }
            {
                const auto [j, k] = neg2.back();
                neg2.pop_back();
                ans[j][k] = x + 2;
            }
        }
        while (neg2.size())
        {
            assert(pos.size() >= 2);
            const int x = find(3);
            assert(x != -1);
            erase(x, 3);
            {
                const auto [j, k] = neg2.back();
                neg2.pop_back();
                ans[j][k] = x + 2;
            }
            for (int t = 0; t < 2; ++t)
            {
                const auto [j, k] = pos.back();
                pos.pop_back();
                ans[j][k] = x + t;
            }
        }
        dbg("pos.size()=%d neg.size()=%d\n", int(pos.size()), int(neg.size()));
        assert(pos.size() == neg.size());
        while (pos.size())
        {
            const int x = find(2);
            dbg("find len=2 x=%d\n", x);
            assert(x != -1);
            erase(x, 2);
            {
                const auto [j, k] = pos.back();
                pos.pop_back();
                ans[j][k] = x;
            }
            {
                const auto [j, k] = neg.back();
                neg.pop_back();
                ans[j][k] = x + 1;
            }
        }
    }
};
signed main()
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