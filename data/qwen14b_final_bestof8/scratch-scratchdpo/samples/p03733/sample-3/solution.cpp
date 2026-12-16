#include<stdio.h>
int main(){
    int n;
    long long t;
    scanf("%d %lld",&n,&t);
    long long pre;
    long long ans=0;
    scanf("%lld",&pre);
    for(int i=1;i<n;++i){
        long long x;
        scanf("%lld",&x);
        ans+=x-pre>t? t:x-pre;
        pre=x;
    }
    ans+=t;
    printf("%lld",ans);
}
