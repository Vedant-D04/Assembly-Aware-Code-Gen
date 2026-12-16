#include <stdio.h>
int main(){
    int n;
    scanf("%d",&n);
    int v[n],c[n];
    for(int i=0;i<n;i++)
        scanf("%d",&v[i]);
    for(int i=0;i<n;i++)
        scanf("%d",&c[i]);
    int mx=0;
    for(int i=1;i<(1<<n);i++){
        int x=0,y=0;
        for(int j=0;j<n;j++)
            if(i&(1<<j)){
                x+=v[j];
                y+=c[j];
            }
        mx=(x-y)>mx?(x-y):mx;
    }
    printf("%d",mx);
    return 0;
}
