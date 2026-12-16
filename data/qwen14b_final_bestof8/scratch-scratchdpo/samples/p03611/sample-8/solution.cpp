#include<stdio.h>
int a[100001],b[200001];
int main(){
    int n,i,j,maxn=0,t;
    scanf("%d",&n);
    for(i=1;i<=n;i++){
        scanf("%d",&a[i]);
        b[a[i]+100000]++;
    }
    for(i=0;i<=200000;i++){
        if(b[i]>maxn) maxn=b[i];
    }
    printf("%d\n",maxn);
}
