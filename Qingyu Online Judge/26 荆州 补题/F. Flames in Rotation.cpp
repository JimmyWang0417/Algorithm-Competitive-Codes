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
    VI sum,lazy;
    void init(int n){lazy=sum=VI(4*n+5,0);}
    void pushdown(int p,int l,int r){
        if(lazy[p]){
            int mid=(l+r)>>1;
            lazy[lc]^=1,sum[lc]=(mid-l+1)-sum[lc];
            lazy[rc]^=1,sum[rc]=(r-mid)-sum[rc];
            lazy[p]=0;
        }
    }
    void pushup(int p){sum[p]=sum[lc]+sum[rc];}
    int query(int p,int l,int r,int L,int R){
        if(L<=l&&r<=R)return sum[p];
        if(R<L)return 0;
        pushdown(p,l,r);
        int mid=(l+r)>>1,ret=0;
        if(L<=mid)ret+=query(lc,l,mid,L,R);
        if(mid<R)ret+=query(rc,mid+1,r,L,R);
        return ret;
    }
    void flip(int p,int l,int r,int L,int R){
        if(R<L)return;
        if(L<=l&&r<=R){
            lazy[p]^=1;
            sum[p]=r-l+1-sum[p];
            return;
        }
        pushdown(p,l,r);
        int mid=(l+r)>>1;
        if(L<=mid)flip(lc,l,mid,L,R);
        if(mid<R)flip(rc,mid+1,r,L,R);
        pushup(p);
    }
    void insert(int p,int l,int r,int x,int d){
        if(l==r){
            lazy[p]=0;
            sum[p]=d;
            return;
        }
        pushdown(p,l,r);
        int mid=(l+r)>>1;
        if(x<=mid)insert(lc,l,mid,x,d);
        if(mid<x)insert(rc,mid+1,r,x,d);
        pushup(p);
    }
}T;

int n,q;
vector<vector<array<int,3>>> ask;
VI ans,a,pos;
set<int> L,R;

VI bf_k1(){
    VI vis(n+2,0);
    for(int i=1;i<=n;++i){
        int p=pos[i];
        if(vis[p-1]||vis[p+1])continue;
        vis[p]=1;
    }
    return vis;
}

void rebuild(int p){
    for(int i=max(1ll,p-5);i<=n&&i<=p+5;++i){
        if(i>1){
            L.erase(i);
            if(a[i-1]<a[i])L.insert(i);
        }
        if(i<n){
            R.erase(i);
            if(a[i]>a[i+1])R.insert(i);
        }
    }
}

void solve(){
    n=read(),q=read();
    a=pos=VI(n+1,0),ask.resize(n+1);
    ans.resize(q);
    T.init(n);
    for(int i=1;i<=n;++i){
        a[i]=read();
        pos[a[i]]=i;
    }
    for(int i=1;i<=n;++i){
        if(i>1&&a[i-1]<a[i])L.insert(i);
        if(i<n&&a[i]>a[i+1])R.insert(i);
    }
    L.insert(1);
    R.insert(n);
    for(int i=0;i<q;++i){
        int k=read(),l=read(),r=read();
        ask[k].push_back({l,r,i});
    }
    VI bf=bf_k1();
    T.init(n);
    for(int i=1;i<=n;++i){
        // printf("%lld ",bf[i]);
        T.insert(1,1,n,i,bf[i]);
    }
    // puts("");
    for(int k=1;k<=n;++k){
        // printf("k=%lld\n",k);
        // for(int i=1;i<=n;++i){
        //     printf("%lld ",T.query(1,1,n,i,i));
        // }
        // puts("");
        for(auto [l,r,id]:ask[k]){
            ans[id]=T.query(1,1,n,l,r);
        }
        int p=pos[k];
        if(p==1){
            auto it=R.upper_bound(p);
            int pR=*it;
            if(pR==p+1){
                if(pR==n||!T.query(1,1,n,pR+1,pR+1)){
                    T.insert(1,1,n,pR,1);
                }
            }else{
                if(pR==n||!T.query(1,1,n,pR+1,pR+1)){
                    T.flip(1,1,n,p+1,pR);
                }else{
                    T.flip(1,1,n,p+1,pR-1);
                }
            }
        }else if(p==n){
            auto it=L.lower_bound(p);
            --it;
            int pL=*it;
            if(pL==p-1){
                if(pL==1||!T.query(1,1,n,pL-1,pL-1)){
                    T.insert(1,1,n,pL,1);
                }
            }else{
                if(pL==1||!T.query(1,1,n,pL-1,pL-1)){
                    T.flip(1,1,n,pL,p-1);
                }else{
                    T.flip(1,1,n,pL+1,p-1);
                }
            }
        }else{
            auto it=L.lower_bound(p);
            --it;
            int pL=*it;
            it=R.upper_bound(p);
            int pR=*it;
            //[pL,p]
            if(pL==p-1){
                if(pL==1||!T.query(1,1,n,pL-1,pL-1)){
                    T.insert(1,1,n,pL,1);
                }
            }else{
                if(pL==1||!T.query(1,1,n,pL-1,pL-1)){
                    T.flip(1,1,n,pL,p-1);
                }else{
                    T.flip(1,1,n,pL+1,p-1);
                }
            }
            //[p,pR]
            if(pR==p+1){
                if(pR==n||!T.query(1,1,n,pR+1,pR+1)){
                    T.insert(1,1,n,pR,1);
                }
            }else{
                if(pR==n||!T.query(1,1,n,pR+1,pR+1)){
                    T.flip(1,1,n,p+1,pR);
                }else{
                    T.flip(1,1,n,p+1,pR-1);
                }
            }
        }
        a[p]=n+k;
        int flg=1;
        if(p>1&&T.query(1,1,n,p-1,p-1))flg=0;
        if(p<n&&T.query(1,1,n,p+1,p+1))flg=0;
        T.insert(1,1,n,p,flg);
        rebuild(p);
    }
    for(int i:ans)printf("%lld\n",i);
}

signed main(){
    // for(int cas=read();cas--;){
        solve();
    // }
}