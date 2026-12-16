#include<stdio.h>
#include<algorithm>

int main(){
    int n;
    scanf("%d",&n);
    int arr[n];
    for(int i=0;i<n;i++)
        scanf("%d",&arr[i]);
    std::sort(arr,arr+n);
    long long ans=0;
    for(int i=0;i<n/2;i++){
        ans+=(arr[i]+arr[n-i-1]);
    }
    printf("%lld\n",ans);
}
