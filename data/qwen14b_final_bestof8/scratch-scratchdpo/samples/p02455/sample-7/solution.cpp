#include<cstdio>
#define MAXN 1000005
int cnt[MAXN];
int main(){
	int n,x;
	scanf("%d",&n);
	while(n--){
		int t;
		scanf("%d%d",&t,&x);
		if(t==0){
			cnt[x]++;
			printf("%d\n",cnt[x]);
		}
		else{
			printf("%d\n",cnt[x]>0?1:0);
		}
	}
	return 0;
}
