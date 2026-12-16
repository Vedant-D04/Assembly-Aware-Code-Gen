#include<stdio.h>
int main(){
    int n,m,a[100000],s=0,r=0;
    scanf("%d%d",&n,&m);
    for(int i=0;i<n;++i){
        scanf("%d",&a[i]);
        s+=a[i];
        if(s%m==0) ++r;
    }
    for(int i=1;i<n;++i){
        s-=a[i-1];
        int t=s;
        for(int j=i;j<n;++j){
            t+=a[j];
            if(t%m==0) ++r;
        }
    }
    printf("%d\n",r);
    return 0;
}
