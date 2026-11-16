#include <bits/stdc++.h>
using namespace std;

using LL = long long;
using PLL = pair<LL, LL>;
#define x first
#define y second

struct Main {
    int n, m, k;
    Main() {
        cin >> n >> m >> k;
        int c11 = 0, c1m = 0, cn1 = 0, cnm = 0;
        bool valid = true;
        for (int i = 0; i < k; ++i) {
            int x, y, c;
            cin >> x >> y >> c;
            if (x == 1 && y == 1)
                ++c11;
            else if (x == 1 && y == m)
                ++c1m;
            else if (x == n && y == 1)
                ++cn1;
            else if (x == n && y == m)
                ++cnm;
            else
                valid = false;
        }
        if (!valid) {
            cout << "-1\n";
            return;
        }
        if (n == 1 && m == 1)
            cout << 0 << '\n';
        else if (n == 1)
            cout << max(c11, c1m) * 2 - k << '\n';
        else if (m == 1)
            cout << max(c11, cn1) * 2 - k << '\n';
        else
            cout << (max(c11, cnm) + max(cn1, c1m)) * 2 - k << '\n';
    }
};

int main() {
#ifndef LOCAL
    cin.tie(nullptr)->sync_with_stdio(false);
#endif
    int t;
    cin >> t;
    while (t--) Main();
    return 0;
}
