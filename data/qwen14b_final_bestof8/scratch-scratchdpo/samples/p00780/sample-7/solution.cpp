#include<cstdio>
int isPrime(int x)
{
	for(int i=2;i*i<=x;i++)
		if(x%i==0)return 0;
	return 1;
}
int main()
{
	int n;
	while(scanf("%d",&n),n)
	{
		int cnt=0;
		for(int i=2;i<=n/2;i++)
			if(isPrime(i)&&isPrime(n-i))cnt++;
		printf("%d\n",cnt);
	}
}
