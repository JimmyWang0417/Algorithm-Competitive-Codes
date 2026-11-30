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

constexpr int mo=998244353;
inline int qpow(int x,int t=mo-2){
    int ret=1;
    for(;t;t>>=1,x=x*x%mo)if(t&1)ret=ret*x%mo;
    return ret;
}
inline void red(int &x){x>=mo?x-=mo:0;}

VI fac,ifac,inv;

inline int binom(int n,int m){
    if(n<0||m<0||n<m)return 0;
    return fac[n]*ifac[m]%mo*ifac[n-m]%mo;
}

int box(int n,int m){return binom(n+m-1,m-1);}

signed main(){
    constexpr int V=1e7+5;
    fac=ifac=inv=VI(V,1);
    for(int i=1;i<V;++i){
        fac[i]=fac[i-1]*i%mo;
    }
    ifac[V-1]=qpow(fac[V-1]);
    for(int i=V-1;i;--i){
        ifac[i-1]=ifac[i]*i%mo;
        inv[i]=ifac[i]*fac[i-1]%mo;
    }
    int n=read(),m=read(),k=read(),ans=0;
    VI c(n+1,0),d(n+1,0),e;
    auto sgn=[&](int x)->int{
        return x&1?mo-1:1;
    };
    for(int t=1;t<=n;++t){
        // printf("c[%lld]:\n",t);
        for(int i=0;i<=t;++i){
            int R1=sgn(i)*binom(t,i)%mo;
            int R2=box(m*t+1-i*(2*m+1),t);
            // printf("%lld %lld\n",R1,R2);
            red(c[t]+=R1*R2%mo);
        }
        c[t]=c[t]*inv[t]%mo;
    }
    auto mul=[&](VI &x,VI &y)->VI{
        VI ret(n+1,0);
        for(int i=0;i<=n;++i){
            for(int j=0;j<=i;++j){
                red(ret[i]+=x[j]*y[i-j]%mo);
            }
        }
        return ret;
    };
    e=c,d[0]=1;
    for(int r=k-1;r;r>>=1,e=mul(e,e)){
        if(r&1)d=mul(d,e);
    }
    // printf("c:");
    for(int i=0;i<=n;++i){
        red(ans+=c[i]*i%mo*d[n-i]%mo);
        // printf("%lld ",c[i]);
    }
    // puts("");
    printf("%lld\n",ans);
}