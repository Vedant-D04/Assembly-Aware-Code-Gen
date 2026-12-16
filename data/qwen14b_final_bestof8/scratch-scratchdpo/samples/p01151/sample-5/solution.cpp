#include<cstdio>
#define N 52
int n,i,j,a[N],b[N];
main(){
    while(scanf("%d",&n)&&n){
        for(i=0;i<n;i++)scanf("%d",&a[i]);
        for(i=0;i<n;i++){
            b[0]=a[i];j=1;
            for(int k=0;k<n;k++)if(k!=i){
                int t=0;
                for(int l=0;l<j;l++)if(b[l]%a[k]==0)t=1;
                if(t){b[j++]=a[k];}
            }
            if(j==n){for(i=0;i<n;i++)printf("%d ",b[i]);puts("");goto end;}
        }
        puts("No");
        end:;
    }
}
