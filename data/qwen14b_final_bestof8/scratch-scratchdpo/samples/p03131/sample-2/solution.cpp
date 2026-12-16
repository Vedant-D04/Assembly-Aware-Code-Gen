#include <cstdio>
using namespace std;

int main(){
    long long k,a,b;
    scanf("%lld %lld %lld",&k,&a,&b);
    if(a>=b){
        printf("%lld\n",k+1);
    }else{
        long long t=k/(a+1);
        long long ans=k-t*a+(t+1)*b;
        printf("%lld\n",ans);
    }
}
