#include<cstdio>
int mp[10][10],a[201][201],h,w,tot;
main(){
scanf("%d%d",&h,&w);
for(int i=0;i<10;++i)
 for(int j=0;j<10;++j)
  scanf("%d",mp[i]+j);
for(int i=1;i<=h;++i)
 for(int j=1;j<=w;++j){
  scanf("%d",a[i]+j);
  if(a[i][j]!=-1)tot+=mp[a[i][j]][1];
 }
printf("%d\n",tot);
}
