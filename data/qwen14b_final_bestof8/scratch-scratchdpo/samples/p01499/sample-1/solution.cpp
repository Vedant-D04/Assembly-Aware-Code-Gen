#include <cstdio>
using namespace std;
int n,t;
long long ans=1,m=1000000007;
int main(){
scanf("%d%d",&n,&t);
for(int i=0;i<n;++i){
int x; scanf("%d",&x);
if(x>t) ans=ans*(x-t)%m;
}
printf("%lld\n",ans);
return 0;
}
