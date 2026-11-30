#include <bits/stdc++.h>
#define int long long
#define VI vector<int>
using namespace std;

inline int read(){
    int x=0,f=1;char ch=getchar();
    for(;!isdigit(ch);ch=getchar())f^=ch=='-';
    for(;isdigit(ch);ch=getchar())x=x*10+(ch^48);
    return f?x:-x;
}

void solve(){
    int maxm=0,maxa,n=read();
    VI a(n),m(n);
    for(int i=0;i<n;++i){
        a[i]=read(),m[i]=read();
        a[i]=(a[i]%m[i]+m[i])%m[i];
        if(m[i]>maxm){
            maxm=m[i];
            maxa=a[i];
        }
    }
    for(int i=0;i<n;++i){
        if(maxm%m[i]!=0){
            puts("NO");
            return;
        }else if((maxm+maxa)%m[i]!=a[i]){
            puts("NO");
            return;
        }
    }
    puts("YES");
}

signed main(){
    for(int cas=read();cas--;){
        solve();
    }
}