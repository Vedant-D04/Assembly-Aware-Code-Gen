#include<cstdio>
#define maxn 10005
bool prime[maxn];
int main(){
	int n;
	prime[1]=false;
	for(int i=2;i<=maxn;i++)
		prime[i]=true;
	for(int i=2;i*i<=maxn;i++)
		if(prime[i])
			for(int j=i*i;j<=maxn;j+=i)
				prime[j]=false;
	while(scanf("%d",&n)!=EOF){
		int cnt=0;
		for(int i=1,j=n;i<j;i++,j--)
			if(prime[i]&&prime[j])
				cnt++;
		printf("%d\n",cnt);
	}
	return 0;
}
