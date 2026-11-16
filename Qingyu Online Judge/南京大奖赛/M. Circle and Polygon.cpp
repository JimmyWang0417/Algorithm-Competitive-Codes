#include <bits/stdc++.h>
using namespace std;

#ifdef LOCAL
    #include <local/dbg.h>
#else
    #define dbg(...) 42
#endif

#define all(x) (x).begin(), (x).end()

using LL = long long;
using PLL = pair<LL, LL>;
#define x first
#define y second

constexpr PLL O = PLL{0, 0};

constexpr PLL operator+(const PLL &a, const PLL &b) {
    return PLL{a.x + b.x, a.y + b.y};
}
constexpr PLL operator-(const PLL &a, const PLL &b) {
    return PLL{a.x - b.x, a.y - b.y};
}

constexpr LL dot(const PLL &a, const PLL &b) {
    return a.x * b.x + a.y * b.y;
}
constexpr LL cross(const PLL &a, const PLL &b) {
    return a.x * b.y - a.y * b.x;
}

using i128 = __int128_t;
#define N 1024
i128 tab[N][N];
const bool __init_tab = []() -> bool {
    for (int i = 0; i < N; ++i) {
        tab[0][i] = tab[i][0] = tab[i][i] = i;
        tab[1][i] = tab[i][1] = 1;
    }
    for (int i = 3; i < N; ++i) {
        for (int j = 2; j < i; ++j) {
            tab[i][j] = tab[j][i] = tab[j][i % j];
        }
    }
    return 1;
}();
i128 gc(i128 x, i128 y) {
    if (x < N && y < N) return tab[x][y];
    return y ? gc(y, x % y) : x;
}
struct frac { // fraction
    i128 a, b; // a/b
    void adjust() {
        if (!a)
            b = 1;
        else {
            bool f = 0;
            if (a < 0) a = -a, f = 1;
            if (b < 0) b = -b, f ^= 1;
            i128 g = gc(a, b);
            a /= g, b /= g;
            if (f) a = -a;
        }
    }
    friend bool operator<(const frac &A, const frac &B) {
        i128 l = A.b / gc(A.b, B.b) * B.b;
        return A.a * (l / A.b) < B.a * (l / B.b);
    }
    friend bool operator==(const frac &A, const frac &B) {
        return A.a == B.a && A.b == B.b;
    }
    friend frac operator+(const frac &A, const frac &B) {
        frac res;
        res.b = A.b / gc(A.b, B.b) * B.b;
        res.a = A.a * (res.b / A.b) + B.a * (res.b / B.b);
        res.adjust();
        return res;
    }
    friend frac operator*(const frac &A, const frac &B) {
        frac res{A.a * B.a, A.b * B.b};
        res.adjust();
        return res;
    }
};

ostream &operator<<(ostream &o, i128 x) {
    static string s;
    s = "";
    while (x) {
        s.push_back('0' + (x % 10));
        x /= 10;
    }
    reverse(all(s));
    o << s;
    return o;
}
ostream &operator<<(ostream &o, const frac &x) {
    o << "(" << x.a << ", " << x.b << ")";
    return o;
}

struct Main {
    int n;
    vector<PLL> a;
    map<frac, int> in, out, off;
    void main() {
        read();
        work();
        const vector<pair<frac, int>> vec_in{all(in)};
        const vector<pair<frac, int>> vec_out{all(out)};
        int cur = 0, ans = 0;
        for (int i = 0, j = 0; i < int(vec_in.size()); ++i) {
            const frac &x = vec_in[i].first;
            while (j < int(vec_out.size()) && vec_out[j].first < x) {
                cur -= vec_out[j++].second;
            }
            cur += vec_in[i].second;
            int sub = 0;
            {
                auto it = off.find(x);
                if (it != off.end()) sub = it->second;
            }
            dbg("at", x, cur, sub);
            ans = max(ans, cur - sub);
            while (j < int(vec_out.size()) && !(x < vec_out[j].first)) {
                cur -= vec_out[j++].second;
            }
            dbg("after eps", x, cur);
            ans = max(ans, cur);
        }
        cout << ans << "\n";
    }
    void read() {
        cin >> n;
        a.assign(n, {});
        for (auto &[x, y] : a) cin >> x >> y;
    }
    int find_same_line(const int i) const {
        int j = (i + 1) % n;
        while (1) {
            const int nj = (j + 1) % n;
            if (cross(a[j] - a[i], a[nj] - a[j]) == 0)
                j = nj;
            else
                break;
        }
        return j;
    }
    void add_edge(const int i, const int j) {
        // dbg(i, j);
        const LL sg_j = dot(a[i] - a[j], O - a[j]);
        const LL sg_i = dot(a[j] - a[i], O - a[i]);
        frac len_1{dot(a[i], a[i]), 1};
        frac len_2{dot(a[j], a[j]), 1};
        ++off[len_1];
        // dbg("off 1", len_1);
        if (sg_i <= 0 || sg_j <= 0) {
            if (len_2 < len_1) swap(len_1, len_2);
            // dbg("in 1", len_1);
            // dbg("out 1", len_2);
            ++in[len_1];
            ++out[len_2];
        } else {
            const LL A = a[i].y - a[j].y;
            const LL B = a[j].x - a[i].x;
            const LL C = cross(a[i], a[j]);
            frac len_k{i128(C) * C, A * A + B * B};
            len_k.adjust();
            // dbg("in 2", len_k);
            // dbg("off 1", len_k);
            // dbg("out 1", len_1);
            // dbg("out 1", len_2);
            in[len_k] += 2;
            ++off[len_k];
            ++out[len_1];
            ++out[len_2];
        }
    }
    void work() {
        const int st = find_same_line(0);
        int i = st;
        while (1) {
            int j = find_same_line(i);
            add_edge(i, j);
            if (j == st) break;
            i = j;
        }
    }
};

int main() {
#ifndef LOCAL
    cin.tie(nullptr)->sync_with_stdio(false);
#endif
    int t;
    cin >> t;
    while (t--) Main{}.main();
    return 0;
}
