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
struct frac
{
    i64 x, y;
    frac() = default;
    frac(i64 _x, i64 _y = 1) : x(_x), y(_y)
    {
        while (x % 2 == 0 && y > 1)
        {
            x /= 2;
            y /= 2;
        }
    }
    auto div2() const
    {
        return frac(x, y * 2);
    }
    auto friend operator+(const frac &lhs, const frac &rhs)
    {
        auto Y = max(lhs.y, rhs.y);
        auto X = lhs.x * (Y / lhs.y) + rhs.x * (Y / rhs.y);
        return frac(X, Y);
    }
    auto friend operator-(const frac &lhs, const frac &rhs)
    {
        auto Y = max(lhs.y, rhs.y);
        auto X = lhs.x * (Y / lhs.y) - rhs.x * (Y / rhs.y);
        return frac(X, Y);
    }
    auto friend operator<=>(const frac &lhs, const frac &rhs)
    {
        auto Y = max(lhs.y, rhs.y);
        return lhs.x * (Y / lhs.y) <=> rhs.x * (Y / rhs.y);
    }
};
template <typename T>
struct HashTableBase
{
    constexpr static u64 C = (u64)(2e18 * M_PI) | 71;
    auto operator()(T x) const
    {
        if constexpr (sizeof(T) <= sizeof(int))
            return __builtin_bswap32(x * C);
        else
            return __builtin_bswap64(x * C);
    }
};
template <typename T, typename G>
struct HashTable : public __gnu_pbds::gp_hash_table<T, G, HashTableBase<T>>
{
    using base = __gnu_pbds::gp_hash_table<T, G, HashTableBase<T>>;
    using base::base;
};
auto pack(frac k)
{
    return ((u64)k.x << 6) | (u64)__lg((u64)k.y);
}
struct Main
{
    int n;
    struct info
    {
        frac val;
        int id;
    };
    static inline HashTable<u64, int> table;
    static inline vector<tuple<vector<info>, vector<info>, frac, i64>> memo =
        vector<tuple<vector<info>, vector<info>, frac, i64>>(1000001);
    auto solve(int len) -> tuple<vector<info>, vector<info>, frac, i64> &
    {
        if (get<3>(memo[len]))
            return memo[len];
        if (len == 1)
            return memo[len] = tuple{vector{info{frac(1), 1}}, vector{info{frac(1), 1}}, frac(1), i64(1)};
        int mid = (len + 1) >> 1;
        auto &[lpre, lsuf, lsum, lanswer] = solve(mid);
        auto &[rpre, rsuf, rsum, ranswer] = solve(len - mid);
        for (auto &s : lsuf)
            ++table[pack(frac(s.id) - s.val)];
        i64 cross = 0;
        for (auto &s : rpre)
        {
            auto it = table.find(pack(s.val - frac(s.id)));
            if (it != table.end())
                cross += it->second;
        }
        table.clear();
        auto suf = lsuf;
        auto right = rsum + frac(mid);
        for (auto &[i, _] : suf)
            i = (i + right).div2();
        for (auto [i, id] : rsuf)
        {
            i = i + frac(mid);
            id += mid;
            suf.push_back({i, id});
        }
        auto pre = lpre;
        for (auto [i, id] : rpre)
        {
            i = (lsum + (i + frac(mid))).div2();
            id += mid;
            pre.push_back({i, id});
        }
        return memo[len] = tuple{pre, suf, (lsum + right).div2(), lanswer + ranswer + cross};
    }
    Main()
    {
        cin >> n;
        cout << get<3>(solve(n)) << '\n';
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
