#include<cstdio>
using namespace std;
int main()
{
    int t,n,i,j,a[53];
    while(scanf("%d",&n)&&n){
        for(i=1;i<=n;i++)scanf("%d",&a[i]);
        for(i=1;i<=n;i++){
            for(j=i+1;j<=n;j++){
                if(a[i]<a[j]){
                    int tmp=a[i];a[i]=a[j];a[j]=tmp;
                }
            }
        }
        int flag=1;
        for(i=1;i<n;i++){
            int s=0;
            for(j=1;j<=i;j++)s+=a[j];
            int f=1;
            for(j=i+1;j<=n;j++){
                if(s%a[j]==0){
                    int tmp=a[i+1];a[i+1]=a[j];a[j]=tmp;
                    f=0;break;
                }
            }
            if(f){
                flag=0;break;
            }
        }
        if(flag){
            for(i=1;i<=n;i++)printf("%d ",a[i]);
            printf("\n");
        }
        else printf("No\n");
    }
}
