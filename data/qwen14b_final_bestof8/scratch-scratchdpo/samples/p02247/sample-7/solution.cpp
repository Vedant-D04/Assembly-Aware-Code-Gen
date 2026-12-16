#include<cstdio>
using namespace std;
int main()
{
	int n,m;
	char a[1010],b[1010];
	scanf("%s%s",a,b);
	n=strlen(a),m=strlen(b);
	for(int i=0;i<=n-m;i++)
		if(!memcmp(a+i,b,m))printf("%d\n",i);
}
