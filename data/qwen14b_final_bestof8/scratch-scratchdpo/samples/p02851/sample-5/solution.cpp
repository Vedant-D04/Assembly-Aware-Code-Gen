#include<stdio.h>
int main(){
    long n,k,a,b=0,c=0;
    scanf("%ld %ld",&n,&k);
    for(int i=0;i<n;i++){
        scanf("%ld",&a);
        b=(b+a)%k;
        c+=b==i?1:0;
    }
    printf("%ld",c);
}
