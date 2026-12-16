#include<cstdio>
#include<cmath>
using namespace std;
int n,m,ans;
int main()
{
	scanf("%d",&n);
	for(int i=2;i<=sqrt(n);i++)
		if(n%i==0)
		{
			ans++;
			m=i;
			while(n%m==0)
				n/=m;
		}
	if(n>1) ans++;
	printf("%d",ans);
	return 0;
}
