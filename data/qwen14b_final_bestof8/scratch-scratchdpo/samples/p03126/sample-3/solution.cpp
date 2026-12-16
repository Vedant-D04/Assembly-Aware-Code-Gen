#include <stdio.h>
int n,m,a[30][30],b[31];
int main(){
 scanf("%d%d",&n,&m);
 for(int i=0;i<n;i++){
  int k;
  scanf("%d",&k);
  while(k--)scanf("%d",a[i]+k);
 }
 for(int j=0;j<m;j++){
  b[j]=1;
  for(int i=0;i<n;i++){
   int ok=0;
   for(int k=0;k<30;k++)
    if(a[i][k]==j+1){ok=1;break;}
   if(!ok)b[j]=0;
  }
 }
 int ans=0;
 for(int i=0;i<m;i++)ans+=b[i];
 printf("%d\n",ans);
 return 0;
}
