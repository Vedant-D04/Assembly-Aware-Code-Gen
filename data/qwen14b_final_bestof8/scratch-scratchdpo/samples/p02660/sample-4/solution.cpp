#include<cstdio>
int n,m,a[50],b[50],c[50],d,e,f,g,h,i,j,k,l,o,p,q,r,s,t,u,v,w,x,y,z;
main(){
scanf("%d",&n);
for(i=2;i*i<=n;i++)if(n%i==0){
m++;
a[m]=i;
while(n%i==0)n/=i;
}
if(n>1)m++,a[m]=n;
for(i=1;i<=m;i++)
for(j=1;j<=m;j++)if(a[i]%a[j]==0)break;
else b[++b[0]]=a[i];
for(i=1;i<=b[0];i++){
c[i]=1;
d=b[i];
while(d<n)d*=b[i],c[i]++;
}
for(i=1;i<=b[0];i++)
for(j=1;j<=b[0];j++)if(c[i]%c[j]==0)break;
else d++,e+=c[i];
printf("%d",d);
}
