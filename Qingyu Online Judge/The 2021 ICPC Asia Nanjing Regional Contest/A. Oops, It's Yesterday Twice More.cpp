#include <bits/stdc++.h>
using namespace std;
int main(){
    int n,a,b,tagx=0,tagy=0;
    cin>>n>>a>>b;
    if(n-a<a-1)tagx=1;
    if(n-b<b-1)tagy=1;
    a=min(n-a,a-1);
    b=min(n-b,b-1);
    for(int i=1;i<n;++i){
        if(tagx)putchar('D');
        else putchar('U');
    }
    for(int i=1;i<n;++i){
        if(tagy)putchar('R');
        else putchar('L');
    }
    for(int i=1;i<=a;++i){
        if(tagx)putchar('U');
        else putchar('D');
    }
    for(int i=1;i<=b;++i){
        if(tagy)putchar('L');
        else putchar('R');
    }
    puts("");
}