#include<cstdio>
int main(){
    long long n;
    scanf("%lld",&n);
    int ans=10;
    for(long long i=1;i*i<=n;i++){
        if(n%i==0){
            int t=0;
            long long j=n/i;
            while(i){t++;i/=10;}
            while(j){t++;j/=10;}
            ans=(ans>t)?t:ans;
        }
    }
    printf("%d",ans);
}
