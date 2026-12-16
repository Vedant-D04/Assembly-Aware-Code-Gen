#include<cstdio>
using namespace std;
long long n,m,a[200005],s,t,p;
int main(){
	scanf("%lld%lld",&n,&m);
	for(int i=1;i<=n;i++)
	{
		scanf("%lld",&a[i]);
		a[i]%=m;
	}
	s=a[1];
	t=1;
	p=s==t;
	for(int i=2;i<=n;i++)
	{
		s=(s+a[i])%m;
		t++;
		if(s==t)
			p++;
		for(int j=i-1;j>=1;j--)
		{
			s=(s-a[j]+m)%m;
			t--;
			if(s==t)
				p++;
		}
	}
	printf("%lld\n",p);
	return 0;
}
