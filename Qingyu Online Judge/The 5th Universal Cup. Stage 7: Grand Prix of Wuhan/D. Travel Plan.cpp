#include <bits/stdc++.h>
#define int long long
#define VI vector<int>
#define VVI vector<VI>
using namespace std;
inline int read(){
    int x=0,f=1;char ch=getchar();
    for(;!isdigit(ch);ch=getchar())f^=ch=='-';
    for(;isdigit(ch);ch=getchar())x=x*10+(ch^48);
    return f?x:-x;
}

VVI son;

VI a,d,FA,sze,dfn;
VVI adj;
int n,m,tag,dfntot;


void dfs(int u,int fa){
    dfn[u]=++dfntot,sze[u]=1;
    for(int v:son[u]){
        dfs(v,u);
        sze[u]+=sze[v];
    }
}

int chk(int x,int y){//y in the subtree of x
    return dfn[x]<=dfn[y]&&dfn[y]<=dfn[x]+sze[x]-1;
}

void solve(){
    n=read(),m=read(),dfntot=tag=0;
    sze=dfn=d=a=FA=VI(n+1,0);
    adj.assign(n+1,{});
    son=adj;
    for(int i=1;i<=n;++i){
        a[i]=read();
        if(!a[i]){
            if(!tag){
                tag=i;
            }else tag=-1;
        }
    }
    for(int i=1;i<=n;++i){
        d[i]=read();
        for(int j=1;j<=d[i];++j){
            int x=read();
            adj[i].push_back(x);
            if(a[i]!=0){
                if(a[i]==a[x]){
                    tag=-1;
                }else if(a[i]-a[x]==1){
                    if(!FA[i]){
                        FA[i]=x;
                        son[x].push_back(i);
                    }else tag=-1;
                }
            }
        }
    }
    // for(int i=1;i<=n;++i)printf("%lld ",FA[i]);
    // puts("");
    if(tag==-1){
        puts("-1");
        return;
    }
    dfs(tag,0);
    for(int i=1;i<=n;++i)for(int j:adj[i]){
        if(a[i]<a[j]){
            if(!chk(i,j))tag=-1;
        }else if(a[i]>a[j]){
            if(!chk(j,i))tag=-1;
        }
    }
    if(tag==-1){
        puts("-1");
        return;
    }
    printf("%lld\n",tag);
    for(int i=1;i<=n;++i,puts("")){
        for(int j:adj[i])if(FA[j]==i)printf("%lld ",j);
        for(int j:adj[i])if(FA[j]!=i)printf("%lld ",j);
    }
}

signed main(){
    solve();
}
