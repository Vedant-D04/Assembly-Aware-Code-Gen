#include<cstdio>
using namespace std;
int n,A,B,P=1000000007;
long long s[100005];
int main()
{
	scanf("%d%d%d",&n,&A,&B);
	for (int i=1;i<=n;i++) scanf("%lld",&s[i]);
	long long x=0,y=0;
	for (int i=1;i<n;i++)
	{
		int d=s[i+1]-s[i];
		if (d>=A) x=(x+y+1)%P;
		else if (d>=B) y=(y+x+1)%P;
	}
	printf("%d",((x+y+1)%P+P-1)%P);
	return 0;
}
