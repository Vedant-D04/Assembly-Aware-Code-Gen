#include <stdio.h>
int main(){
    int n,t;
    scanf("%d%d",&n,&t);
    int s[n];
    for(int i=0;i<n;i++){
        scanf("%d",&s[i]);
    }
    long long ans=0;
    for(int i=0;i<n;i++){
        if(i==0){
            ans+=t;
        }else{
            if(s[i]-s[i-1]<t){
                ans+=(s[i]-s[i-1]);
            }else{
                ans+=t;
            }
        }
    }
    printf("%lld",ans);
}
