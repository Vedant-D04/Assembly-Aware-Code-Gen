#include<cstdio>
using namespace std;
int n,e,t,now=0,ans=0;
int main(){
	scanf("%d%d%d",&n,&e,&t);
	while(n--){
		int x;scanf("%d",&x);
		ans+=max(0,x-now-t);
		now=x+t;
	}
	ans+=e-now;
	printf("%d\n",ans);
	return 0;
}
