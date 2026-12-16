#include<stdio.h>
int main()
{
    int n;
    scanf("%d",&n);
    long long a[n],b[n],sum_a=0,sum_b=0,dif=0;
    for(int i=0;i<n;i++){
        scanf("%lld",&a[i]);
        sum_a+=a[i];
    }
    for(int i=0;i<n;i++){
        scanf("%lld",&b[i]);
        sum_b+=b[i];
    }
    if(sum_a<sum_b){
        printf("-1");
        return 0;
    }
    for(int i=0;i<n;i++){
        if(a[i]<b[i]){
            dif+=(b[i]-a[i]);
        }
    }
    if(dif==0){
        printf("0");
        return 0;
    }
    long long count=0;
    for(int i=0;i<n;i++){
        if(a[i]>b[i]){
            if(a[i]-b[i]>=dif){
                count++;
                break;
            }
            else{
                count++;
                dif-=(a[i]-b[i]);
            }
        }
    }
    if(dif!=0){
        printf("-1");
    }
    else{
        printf("%lld",count);
    }
    return 0;
}
