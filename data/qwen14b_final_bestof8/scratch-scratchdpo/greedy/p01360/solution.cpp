#include<cstdio>
int main(){
	int n;
	while(scanf("%d",&n),n!=42){
		int ans=0;
		int last=-1;
		while(n!=35){
			if(last==n)ans++;
			last=n;
			scanf("%d",&n);
		}
		printf("%d\n",ans);
	}
	return 0;
}
