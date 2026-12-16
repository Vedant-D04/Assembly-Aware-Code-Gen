#include<cstdio>
#define LL long long
#define REP(i,n) for(int i=0;i<(n);i++)
using namespace std;
int n,m,k,x,y,ans[10],f[10];
int main(){
	scanf("%d%d%d",&n,&m,&k);
	n-=2;m-=2;
	ans[0]=n*m;
	for(int i=0;i<k;i++){
		scanf("%d%d",&x,&y);
		x--;y--;
		int t=min(x,min(y,min(n-x-1,m-y-1)));
		REP(j,t+1){
			ans[j]--;
			ans[j+t+1]++;
		}
	}
	for(int i=1;i<10;i++)ans[i]+=ans[i-1];
	REP(i,10)printf("%d\n",ans[i]);
	return 0;
}
