#include<stdio.h>
int main(){
    long long n;
    scanf("%lld",&n);
    int res=1000000000;
    for(long long i=1;i*i<=n;++i){
        if(n%i==0){
            int t1=0,t2=0,k=i,l=n/i;
            while(k){k/=10; ++t1;}
            while(l){l/=10; ++t2;}
            res=(res>t1+t2)?t1+t2:res;
        }
    }
    printf("%d",res);
}
