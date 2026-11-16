#include <bits/stdc++.h>
#define int long long
using namespace std;
inline int read(){
    int x;
    cin>>x;
    return x;
}

signed main(){
    int n=read(),sh=0,ans=1;
    string x;
    for(int i=1;i<=n;++i){
        cin>>x;
        if(x=="yeshenle"){
            if(sh==1){
                ++ans;
                sh=0;
            }
        }else if(x=="zaoshanghao"){
            sh=1;
        }else{
            continue;
        }
    }
    printf("%lld\n",ans);
}
