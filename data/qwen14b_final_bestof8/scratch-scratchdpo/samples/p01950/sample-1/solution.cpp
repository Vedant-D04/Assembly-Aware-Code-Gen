#include<cstdio>
using namespace std;
int n,m;
int ans=0;
int a[100005];
bool b[100005];
int main(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=m;i++){
		int x,y;
		scanf("%d%d",&x,&y);
		a[x]|=1<<y;
		a[y]|=1<<x;
	}
	int now=a[1];
	b[1]=1;
	while(now!=((1<<n)-1)){
		int next=0;
		for(int i=1;i<=n;i++){
			if(b[i])continue;
			if(a[i]&now){
				next|=a[i];
				b[i]=1;
			}
		}
		if(next==now){
			printf("-1\n");
			return 0;
		}
		now=next;
		ans++;
	}
	printf("%d\n",ans);
	return 0;
}
