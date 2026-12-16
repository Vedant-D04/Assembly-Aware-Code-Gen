#include<cstdio>
#include<algorithm>
using namespace std;
char c[100005];int n,m,i,j,k,a,b;
int main()
{
	scanf("%s",c+1);
	n=strlen(c+1);m=n/2;
	if(n&1)k=1;
	for(i=1;i<=n;++i)
	{
		if(c[i]=='g')
		{
			if(a<m)++a,++b;
			else if(b)a--,b--;
		}
		else
		{
			if(b<m)++b,++a;
			else if(a)b++,a--;
		}
	}
	printf("%d\n",a-b-k);
	return 0;
}
