#include<cstdio>
int main(){
	int n,e,t;
	scanf("%d%d%d",&n,&e,&t);
	int last=0,ans=0;
	for(int i=0;i<n;++i){
		int x;
		scanf("%d",&x);
		ans+=(x-last)*2+t;
		last=x;
	}
	ans+=e-last;
	printf("%d\n",ans);
	return 0;
}
