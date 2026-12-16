#include<cstdio>
#include<cstring>
#define N 10005
int p[N],pcnt=0;
int num[N];
int main(){
	int i,j,n;
	for(i=2;i<=N;++i){
		if(num[i]==0){
			p[pcnt++]=i;
			for(j=i*2;j<=N;j+=i)num[j]=1;
		}
	}
	while(scanf("%d",&n)!=EOF&&n!=0){
		int ans=0;
		for(i=0;i<pcnt;++i){
			int sum=0;
			for(j=i;j<pcnt;++j){
				sum+=p[j];
				if(sum==n){++ans;break;}
				else if(sum>n)break;
			}
		}
		printf("%d\n",ans);
	}
	return 0;
}
