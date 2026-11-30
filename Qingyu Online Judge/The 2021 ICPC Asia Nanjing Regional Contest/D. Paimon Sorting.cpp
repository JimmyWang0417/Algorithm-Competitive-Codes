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

template<class T>
inline void chmin(T &x,T y){x>y?x=y:x;}
template<class T>
inline void chmax(T &x,T y){x<y?x=y:x;}

int n;
VI a,b,c;

struct fenwick{
    VI s;
    int n;
    fenwick(int _n=0):n(_n){s=VI(n+5,0);}
    inline int lowbit(int x){
        return x&-x;
    }
    void add(int x,int t){
        if(!x)return;
        for(;x<=n;x+=lowbit(x))s[x]+=t;
    }
    int qry(int x){
        int ret=0;chmin(x,n);
        for(;x;x-=lowbit(x))ret+=s[x];
        return ret;
    }
}t;

// int bf(VI x){
//     // puts("==============================");
//     int ret=0;
//     for(int i=0;i<x.size();++i/*,puts("---------")*/){
//         // printf("the %lld-th round\n",i+1);
//         // for(int t:x)printf("%lld ",t);
//         // puts("");
//         for(int j=0;j<x.size();++j){
//             if(x[i]<x[j]){
//                 swap(x[i],x[j]);
//                 ++ret;
//                 // printf(": swap %lld and %lld\n",i,j);
//             }
//         }
//         // printf("->");for(int t:x)printf("%lld ",t);
//         // puts("");
//     }
//     return ret;
// }

void solve(){
    n=read();
    a=b=c=VI(n+1,0);
    t=fenwick(n);
    int maxf=0,cnt=0,tmp=0;
    for(int i=1;i<=n;++i){
        a[i]=read();
        if(!b[a[i]]){
            b[a[i]]=1;
            t.add(a[i],1);
        }
        if(i>1){
            if(a[i]>maxf){
                c[i]=c[i-1]+2+tmp;
                tmp=0;
                cnt=1;
                maxf=a[i];
            }else if(a[i]==maxf){
                ++cnt;
                if(cnt>=2)++tmp;
                c[i]=c[i-1];
            }else{
                if(cnt>=2)++tmp;
                c[i]=c[i-1]+t.qry(n)-t.qry(a[i]);
            }
        }else{
            cnt=1;
            maxf=a[i];
        }
    }
    for(int i=1;i<=n;++i){
        printf("%lld",c[i]);
        if(i<n)putchar(' ');
    }
    puts("");
    // bf(a);
    // for(int i=1;i<=n;++i){
    //     b.push_back(a[i]);
    //     int tmp=bf(b);
    //     printf("i %lld:%lld\n",i,tmp);
    // }
}

signed main(){
    for(int cas=read();cas--;){
        solve();
    }
}