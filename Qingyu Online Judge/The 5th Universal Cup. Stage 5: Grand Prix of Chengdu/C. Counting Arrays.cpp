#include <bits/stdc++.h>
#define int long long
#define VI vector<int>
#define VVI vector<VI>
#define VVVI vector<VVI>

using namespace std;
inline int read(){
    int x=0,f=1;char ch=getchar();
    for(;!isdigit(ch);ch=getchar())f^=ch=='-';
    for(;isdigit(ch);ch=getchar())x=x*10+(ch^48);
    return f?x:-x;
}

constexpr int mo=998244353,N=105;

inline void red(int &x){x>=mo?x-=mo:0;}
inline int qpow(int x,int t=mo-2){
    int ret=1;
    for(;t;t>>=1,x=x*x%mo)if(t&1)ret=ret*x%mo;
    return ret;
}

VVVI dp;
VI pow2;

namespace solve{
    VI p,v;
    VVI f;
    int n,m,tag,ans;
    void work(){
        n=read(),m=read(),tag=ans=0;
        p=v=VI(m+1,0);
        for(int i=1;i<=m;++i){
            p[i]=read(),v[i]=read();
            if(v[i]>=N*N)tag=1;
            if(p[i]==1&&v[i]!=0)tag=1;
            if(i>1&&v[i-1]>v[i])tag=1;
        }
        if(tag){
            puts("0");
            return;
        }
        f=VVI(n+1,VI(n+1,0));
        f[1][0]=1;
        p[0]=1,v[0]=0;
        for(int i=1;i<=m;++i){
            if(p[i]==1)continue;
            int L=p[i]-p[i-1];
            for(int x=0;x<=n;++x)for(int y=0;y<=L&&y+x<=n;++y){
                int tr=v[i]-v[i-1]-L*x;
                if(tr>=0)red(f[p[i]][y+x]+=f[p[i-1]][x]*dp[L][y][tr]%mo);
            }
        }
        for(int i=0;i<=n;++i)red(ans+=f[p[m]][i]*pow2[n-p[m]]%mo);
        printf("%lld\n",ans);
    }
}

signed main(){
    dp=VVVI(N,VVI(N,VI(N*N,0)));
    pow2.assign(N,1);
    for(int i=1;i<N;++i)pow2[i]=pow2[i-1]*2%mo;
    dp[0][0][0]=1;
    for(int i=1;i<N;++i){
        for(int j=0;j<i;++j){
            for(int k=0;k<=i*i;++k){
                red(dp[i][j+1][k+j+1]+=dp[i-1][j][k]);
                red(dp[i][j][k+j]+=dp[i-1][j][k]);
            }
        }
    }
    for(int cas=read();cas--;)
        solve::work();
}