#include <cstdio>
using namespace std;
int main()
{
	long long a,b;
	scanf("%lld%lld",&a,&b);
	while(a!=b)
		if(a>b) a=a-b; else b=b-a;
	printf("%lld",a);
	return 0;
}
