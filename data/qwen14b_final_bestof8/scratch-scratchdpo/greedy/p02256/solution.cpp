#include <stdio.h>

int main(){
    long long int a,b;
    scanf("%lld %lld",&a,&b);
    while(a!=b){
        if(a>b)
            a=a-b;
        else
            b=b-a;
    }
    printf("%lld",a);
}
