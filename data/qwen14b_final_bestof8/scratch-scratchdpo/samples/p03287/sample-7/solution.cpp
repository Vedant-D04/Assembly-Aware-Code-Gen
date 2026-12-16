#include <stdio.h>
int main(){
int n,m,i,j;
long long s=0;
scanf("%d%d",&n,&m);
int a[n];
for(i=0;i<n;i++){
scanf("%d",&a[i]);
s=s+a[i];
}
long long k=0;
for(i=0;i<n;i++){
if(s%m==0)k++;
}
for(i=0;i<n-1;i++){
s=s-a[i];
long long t=0;
for(j=i+1;j<n;j++){
t=t+a[j];
if((s+t)%m==0)k++;
}
}
printf("%lld",k);
return 0;
}
