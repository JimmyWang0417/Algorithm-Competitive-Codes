#include <bits/stdc++.h>
#define int long long
#define VI vector<int>
#define VII vector<array<int, 2>>
using namespace std;
inline int read() {
    int x = 0, f = 1;
    char ch = getchar();
    for (; !isdigit(ch); ch = getchar()) f ^= ch == '-';
    for (; isdigit(ch); ch = getchar()) x = x * 10 + (ch ^ 48);
    return f ? x : -x;
}

string str;
VI pts, oper;

int toint(char x) { return x - '0'; }


void solve() {
    int n = read();
    cin >> str;
    pts.assign(n + 1, 0);
    oper = VI(str.size() + 1, 0);
    int len = str.size();
    for (int i = 1, it = 0; i <= n; ++i) {
        // printf("it=%lld\n",it);
        for (int r = 1; r <= 9; ++r) {
            if (str[it] == 'X') {
                pts[i] += 10;
                if (str[it + 1] == 'X') {
                    pts[i] += 10;
                    if (str[it + 2] == 'X')
                        pts[i] += 10;
                    else
                        pts[i] += toint(str[it + 2]);
                } else {
                    if (str[it + 2] == '/')
                        pts[i] += 10;
                    else
                        pts[i] += toint(str[it + 2]) + toint(str[it + 1]);
                }
                ++it;
            } else if (str[it + 1] == '/') {
                pts[i] += 10;
                if (str[it + 2] == 'X')
                    pts[i] += 10;
                else
                    pts[i] += toint(str[it + 2]);
                ++it, ++it;
            } else {
                pts[i] += toint(str[it]) + toint(str[it + 1]);
                ++it,++it;
            }
        }
        if (str[it] == 'X') {
            pts[i] += 10;
            if (str[it + 1] == 'X') {
                pts[i] += 10;
                if (str[it + 2] == 'X')
                    pts[i] += 10;
                else
                    pts[i] += toint(str[it + 2]);
            } else if (str[it + 2] == '/') {
                pts[i] += 10;
            } else
                pts[i] += toint(str[it + 1]) + toint(str[it + 2]);
            it += 3;
        } else if (str[it + 1] == '/') {
            pts[i] += 10;
            if (str[it + 2] == 'X')
                pts[i] += 10;
            else
                pts[i] += toint(str[it + 2]);
            it += 3;
        } else {
            pts[i] += toint(str[it]) + toint(str[it + 1]);
            it += 2;
        }
    }
    for (int i = 1; i <= n; ++i) printf("%lld ", pts[i]);
    puts("");
}

signed main() {
    for (int cas = read(); cas--;) solve();
}
