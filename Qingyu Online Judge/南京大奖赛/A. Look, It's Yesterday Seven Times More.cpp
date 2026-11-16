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
    int n, m, H, L;
    int r1, c1, r2, c2;
    vector<vector<i64>> a, b;
    // 以下下标从 0 开始，(i, j) 表示整块袋鼠矩形的左上角位置。
    // A[i][j]: (i, j) <-> (i, j + 1) 的移动总次数，包含向左和向右。
    // 合法范围: 0 <= i < n - H + 1, 0 <= j < m - L。
    // B[i][j]: (i, j) <-> (i + 1, j) 的移动总次数，包含向上和向下。
    // 合法范围: 0 <= i < n - H, 0 <= j < m - L + 1。
    // solve 保留输入矩阵的大小；合法范围外的还原值必须为 0，范围内必须非负。
    vector<vector<i64>> A, B;
    template <typename T>
    auto getSize(const vector<vector<T>> &p) -> pair<int, int>
    {
        return {(int)p.size(), p.empty() ? 0 : (int)p.front().size()};
    }
    auto solve(const vector<vector<i64>> &p)
    {
        auto q = p;
        for (int i = 0; i < (int)q.size(); ++i)
            for (int j = 0; j < (int)q.front().size(); ++j)
            {
                if (i - 1 >= 0)
                    q[i][j] -= p[i - 1][j];
                if (j - 1 >= 0)
                    q[i][j] -= p[i][j - 1];
                if (i - 1 >= 0 && j - 1 >= 0)
                    q[i][j] += p[i - 1][j - 1];
            }
        auto r = q;
        for (int i = 0; i < (int)r.size(); ++i)
            for (int j = 0; j < (int)r.front().size(); ++j)
            {
                if (i - H >= 0)
                    r[i][j] += r[i - H][j];
                if (j - L >= 0)
                    r[i][j] += r[i][j - L];
                if (i - H >= 0 && j - L >= 0)
                    r[i][j] -= r[i - H][j - L];
            }
        return r;
    }
    auto check(vector<vector<i64>> &p)
    {
        int rows = (int)p.size() - H + 1;
        int cols = (int)p.front().size() - L + 1;
        for (int i = 0; i < (int)p.size(); ++i)
            for (int j = 0; j < (int)p.front().size(); ++j)
            {
                if (p[i][j] < 0)
                    return false;
                if ((i >= rows || j >= cols) && p[i][j] != 0)
                    return false;
            }
        p.resize(rows);
        for (auto &row : p)
            row.resize(cols);
        return true;
    }
    vector<vector<tuple<char, int, int>>> G;
    vector<i64> remain, degree;
    string answer;
    auto dfs(int u, char col) -> void
    {
        vector<pair<int, char>> st;
        st.emplace_back(u, col);
        while (!st.empty())
        {
            u = st.back().first;
            if (G[u].empty())
            {
                if (st.back().second != 0)
                    answer.push_back(st.back().second);
                st.pop_back();
                continue;
            }
            auto [c, v, id] = G[u].back();
            if (remain[id] == 0)
            {
                G[u].pop_back();
                continue;
            }
            --remain[id];
            st.emplace_back(v, c);
        }
    }
    Main()
    {
        cin >> n >> m;
        cin >> r1 >> c1 >> r2 >> c2;
        a.resize(n, vector<i64>(m - 1));
        b.resize(n - 1, vector<i64>(m));
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m - 1; ++j)
                cin >> a[i][j];
        for (int i = 0; i < n - 1; ++i)
            for (int j = 0; j < m; ++j)
                cin >> b[i][j];
        H = r2 - r1 + 1, L = c2 - c1 + 1;
        if (!check(A = solve(a)) || !check(B = solve(b)))
        {
            cout << "Impossible\n";
            return;
        }
        n = n - H + 1, m = m - L + 1;
        auto calc = [&](int i, int j)
        {
            return i * m + j;
        };
        G.resize(n * m);
        degree.resize(n * m);
        int numEdge = 0;
        i64 length = 0;
        {
            auto [rows, cols] = getSize(A);
            for (int i = 0; i < rows; ++i)
                for (int j = 0; j < cols; ++j)
                {
                    int u = calc(i, j), v = calc(i, j + 1);
                    if (A[i][j] > 0)
                    {
                        G[u].emplace_back('R', v, numEdge);
                        G[v].emplace_back('L', u, numEdge);
                        remain.push_back(A[i][j]);
                        degree[u] += A[i][j];
                        degree[v] += A[i][j];
                        length += A[i][j];
                        ++numEdge;
                    }
                }
        }
        {
            auto [rows, cols] = getSize(B);
            for (int i = 0; i < rows; ++i)
                for (int j = 0; j < cols; ++j)
                {
                    int u = calc(i, j), v = calc(i + 1, j);
                    if (B[i][j] > 0)
                    {
                        G[u].emplace_back('D', v, numEdge);
                        G[v].emplace_back('U', u, numEdge);
                        remain.push_back(B[i][j]);
                        degree[u] += B[i][j];
                        degree[v] += B[i][j];
                        length += B[i][j];
                        ++numEdge;
                    }
                }
        }
        for (int i = 0; i < n * m; ++i)
            sort(G[i].begin(), G[i].end(), greater<>());
        {
            int st = calc(r1 - 1, c1 - 1);
            int cnt = 0;
            for (int i = 0; i < n * m; ++i)
                if (degree[i] & 1)
                    ++cnt;
            if (cnt >= 4 || (cnt >= 2 && degree[st] % 2 == 0))
            {
                cout << "Impossible\n";
                return;
            }
            vector<bool> vis(n * m);
            vector<int> nodes{st};
            vis[st] = true;
            for (int i = 0; i < (int)nodes.size(); ++i)
                for (auto [c, v, id] : G[nodes[i]])
                    if (!vis[v])
                    {
                        vis[v] = true;
                        nodes.push_back(v);
                    }
            for (int i = 0; i < n * m; ++i)
                if (degree[i] > 0 && !vis[i])
                {
                    cout << "Impossible\n";
                    return;
                }
            answer.reserve(length);
            dfs(st, 0);
        }
        reverse(answer.begin(), answer.end());
        cout << answer << '\n';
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
