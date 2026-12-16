#include <cstdio>
#define INF 1000000000
using namespace std;
int n,m,a,b,ans=INF,f[10];
int main(){
scanf("%d%d",&n,&m);
for(int i=0;i<10;i++){
for(int j=0;j<10;j++) scanf("%d",&a);
}
for(int i=0;i<n*m;i++){
scanf("%d",&a);
if(a==-1) continue;
for(int j=0;j<10;j++) f[j]=INF;
f[a]=0;
for(int j=0;j<10;j++){
for(int k=0;k<10;k++){
b=min(f[k]+a,k==j?0:a);
if(b<f[j]){
f[j]=b;
}
}
}
ans=min(ans,f[1]);
}
printf("%d\n",ans);
return 0;
}
