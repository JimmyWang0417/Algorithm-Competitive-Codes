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

constexpr int inf=1e15;

struct SegmentTree{
    #define lc p<<1
    #define rc p<<1|1
    VI lazy,maxf;
    void init(int n){
        lazy.assign(n*4+5,0);
        maxf.assign(n*4+5,-inf);
    }
    void pushdown(int p){
        if(lazy[p]){
            lazy[lc]+=lazy[p],maxf[lc]+=lazy[p];
            lazy[rc]+=lazy[p],maxf[rc]+=lazy[p];
            lazy[p]=0;
        }
    }
    void pushup(int p){
        maxf[p]=max(maxf[lc],maxf[rc]);
    }
    void modify(int p,int l,int r,int L,int R,int d){
        if(R<L)return;
        if(L<=l&&r<=R){
            lazy[p]+=d;
            maxf[p]+=d;
            return;
        }
        pushdown(p);
        int mid=(l+r)>>1;
        if(L<=mid)modify(lc,l,mid,L,R,d);
        if(mid<R)modify(rc,mid+1,r,L,R,d);
        pushup(p);
    }
    void insert(int p,int l,int r,int x,int d){
        if(l==r){
            lazy[p]=0;
            maxf[p]=d;
            return;
        }
        pushdown(p);
        int mid=(l+r)>>1;
        if(x<=mid)insert(lc,l,mid,x,d);
        if(mid<x)insert(rc,mid+1,r,x,d);
        pushup(p);
    }
    int ask(){return maxf[1];}
}T;

VI a,b,c,d,vis,f;
int n,m;

void solve(){
    n=read(),m=read();
    a=b=c=d=VI(m+5),f=VI(m+5,-inf),vis=VI(n+1,0);
    T.init(n);
    for(int i=1;i<=m;++i){
        a[i]=read(),b[i]=read(),c[i]=read(),d[i]=read();
        vis[d[i]]=1;
    }
    for(int i=1;i<=n;++i)if(!vis[i]){
        T.insert(1,1,n,i,0);
    }
    for(int i=m;i;--i){
        f[i]=T.ask();
        T.insert(1,1,n,d[i],f[i]);
        if(c[i]==0){
            if(a[i]>b[i])swap(a[i],b[i]);
            T.modify(1,1,n,1,a[i]-1,1);
            T.modify(1,1,n,a[i]+1,b[i]-1,1);
            T.modify(1,1,n,b[i]+1,n,1);
        }else{
            T.modify(1,1,n,a[i],a[i],1);
            T.modify(1,1,n,b[i],b[i],1);
        }
    }
    printf("%lld\n",m-T.ask());
}

signed main(){
    // for(int cas=read();cas--;){
        solve();
    // }
}