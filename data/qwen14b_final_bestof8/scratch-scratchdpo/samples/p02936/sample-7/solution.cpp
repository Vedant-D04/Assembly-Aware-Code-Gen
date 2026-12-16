#include<cstdio>
int n,m,i,j,x,y,a[400010],b[400010],f[400010],s[400010];
int main()
{
scanf("%d%d",&n,&m);
for(i=1;i<n;++i)
{
scanf("%d%d",&x,&y);
if(x>y) a[x]=y,f[y]=x;
else a[y]=x,f[x]=y;
}
for(i=1;i<=m;++i)
{
scanf("%d%d",&x,&y);
s[x]+=y;
}
for(i=2;i<=n;++i)
s[f[i]]+=s[i];
for(i=1;i<=n;++i)
printf("%d ",s[i]);
return 0;
}
