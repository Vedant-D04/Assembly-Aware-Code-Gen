#include <stdio.h>
#define MAX_N 30
#define MAX_M 30
int n,m;
int k[MAX_N];
int a[MAX_N][MAX_M];
int ans=0;
int main(){
scanf("%d%d",&n,&m);
for(int i=0;i<n;i++){
scanf("%d",&k[i]);
for(int j=0;j<k[i];j++)scanf("%d",&a[i][j]);
}
for(int i=1;i<=m;i++){
int flag=1;
for(int j=0;j<n;j++){
int f=0;
for(int l=0;l<k[j];l++)if(a[j][l]==i){f=1;break;}
if(f==0){flag=0;break;}
}
if(flag==1)ans++;
}
printf("%d\n",ans);
return 0;
}
