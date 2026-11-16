#include <bits/stdc++.h>
#define int __int128
#define VI vector<int>
#define VVI vector<VI>
using namespace std;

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

namespace solve{
    int n,k,ans;
    VI a,b;
    constexpr int inf=3e12;

    int chk(int mid){
        int sup1=mid-1,sup2=k,qq=mid>>1;
        for(int i=1;i<=n;++i){
            if(a[i]>=mid){
                b[i]=0;
                continue;
            }else{
                int need=mid-a[i];
                int c=min(need,min(qq,sup1));
                need-=c,sup1-=c;
                b[i]=c;
                c=min(need,sup2);
                need-=c,sup2-=c;
                if(need)return -1;
            }
        }
        int ret=0;
        for(int i=1;i<=n;++i){
            if(a[i]>mid)++ret;
            else{
                if(b[i]<qq&&sup1){
                    ++ret;
                    --sup1;
                }else if(sup2){
                    ++ret;
                    --sup2;
                }
            }
        }
        return ret;
    }

    void work(){
        n=read(),k=read(),ans=-1;
        a=b=VI(n+1,0);
        for(int i=1;i<=n;++i)a[i]=read();
        int l=1,r=inf;
        while(l<=r){
            int mid=(l+r)>>1;
            int tmp=chk(mid);
            if(tmp==-1)r=mid-1;
            else{
                l=mid+1;
                ans=min(n-2,tmp)+(mid-1)*(n-1)+n;
            }
        }
        write(ans,'\n');
    }
}

signed main(){
    for(int cas=read();cas--;){
        solve::work();
    }
}
