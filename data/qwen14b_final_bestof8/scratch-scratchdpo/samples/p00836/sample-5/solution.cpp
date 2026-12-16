#include<cstdio>
int prime[10000],p=0,n,i,j,ans;
bool vis[10001];
int main(){
	for(i=2;i<=10000;i++){
		if(!vis[i])prime[p++]=i;
		for(j=0;j<p&&i*prime[j]<=10000;j++)
			vis[i*prime[j]]=1;
	}
	while(scanf("%d",&n)!=EOF&&n){
		ans=0;
		for(i=0;prime[i]<n;i++){
			int sum=0;
			for(j=i;sum<n;j++)
				sum+=prime[j];
			if(sum==n)ans++;
		}
		printf("%d\n",ans);
	}
	return 0;
}
