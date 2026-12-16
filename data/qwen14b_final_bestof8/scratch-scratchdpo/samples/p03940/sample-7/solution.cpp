#include<cstdio>
int n,E,T,x[100001],t;
int main(){
scanf("%d%d%d",&n,&E,&T);
for(int i=1;i<=n;i++)scanf("%d",&x[i]);
for(int i=n;i>=1;i--){
t=x[i]-x[i-1]+T;
if(t>E)E=t;
}
printf("%d\n",E);
return 0;
}
