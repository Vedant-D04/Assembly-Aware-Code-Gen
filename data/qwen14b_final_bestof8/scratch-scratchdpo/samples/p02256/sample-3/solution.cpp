#include <stdio.h>
int main(){
    long long int a,b;
    scanf("%lld %lld",&a,&b);
    while(b!=0){
        long long int temp=b;
        b=a%b;
        a=temp;
    }
    printf("%lld",a);
}
