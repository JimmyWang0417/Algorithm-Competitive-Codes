#include <bits/stdc++.h>

#define int __int128
#define VI vector<int>
#define VVI vector<VI>
#define VVVI vector<VVI>
#define VII vector<array<int,2>>
#define VIII vector<array<int,3>>

using namespace std;
using ld=long double;

inline int read(){
    int x=0,f=1;char ch=getchar();
    for(;!isdigit(ch);ch=getchar())f^=ch=='-';
    for(;isdigit(ch);ch=getchar())x=x*10+(ch^48);
    return f?x:-x;
}
inline void write(int x,char ch=0){
    if(x<0)putchar('-');
    if(!x)putchar('0');
    else{
        string line;
        do{
            int d=x%10;
            line+=(d<0?-d:d)+48;
            x/=10;
        }while(x);
        reverse(line.begin(),line.end());
        printf("%s",line.c_str());
    }
    if(ch)putchar(ch);
}
template<class T>
inline void chmin(T &x,T y){x>y?x=y:x;}
template<class T>
inline void chmax(T &x,T y){x<y?x=y:x;}

const int mo=998244353,inf=1e15;
const ld finf=numeric_limits<ld>::infinity();
const double pi=acos(-1);

mt19937 rnd(time(0));

inline void red(int &x){if(x>=mo)x-=mo;}
inline int qpow(int x,int t=mo-2){
    int ret=1;
    for(;t;t>>=1,x=x*x%mo)if(t&1)ret=ret*x%mo;
    return ret;
}

int n,m,ans;
VII fact;
VVI divs,fpow;

void dfs(int u,VI &info){
    if(u>n)divs.push_back(info);
    else{
        int rec=info[0];
        for(int i=0;i<=fact[u][1];++i){
            dfs(u+1,info);
            ++info[u];
            info[0]*=fact[u][0];
        }
        info[u]=0,info[0]=rec;
    }
}

int calc_d(VI &ur){
    int ret=1;
    for(int i=1;i<=n;++i)ret*=(ur[i]+1);
    return ret;
}

int neg_phi(VI ur){
    int ret=1;
    for(int i=1;i<=n;++i){
        if(ur[i]<fact[i][1]){
            ret=ret*fpow[i][fact[i][1]-ur[i]];
            ret=ret/fact[i][0]*(fact[i][0]-1);
        }
    }
    return ret;
}

void solve(){
    n=read(),fact=VII(n+1),divs={},fpow=VVI(n+1);
    for(int i=1;i<=n;++i){
        fact[i][0]=read(),fact[i][1]=read();
        fpow[i].assign(fact[i][1]+1,1);
        for(int j=1;j<=fact[i][1];++j){
            fpow[i][j]=fpow[i][j-1]*fact[i][0];
        }
    }

    VI tmp(n+1,0);
    tmp[0]=1;
    dfs(1,tmp);

    sort(divs.begin(),divs.end());

    int m=divs.size(),ans=neg_phi(VI(n+1,0));

    // write(m,'\n');

    for(int d=1;d<m;++d){
        VI ur(n+1,0);
        for(int i=d;i<m;i+=d){
            for(int j=1;j<=n;++j){
                chmax(ur[j],divs[i][j]);
            }
            if(calc_d(ur)==i/d+1){
                // for(int x:ur)write(x,' ');
                // puts("");
                ans+=neg_phi(ur);
                // printf("->");write(neg_phi(ur),'\n');
            }
        }
    }

    write(ans,'\n');

    return;
}

signed main(){
    for(int cas=read();cas--;){
        solve();

    }
    return 0;
}