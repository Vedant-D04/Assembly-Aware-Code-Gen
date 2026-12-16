#include<cstdio>
using namespace std;
int main()
{
	int t,n;
	int i,j,k;
	while(scanf("%d",&t)!=EOF && t!=0)
	{
		n=t;
		for(i=0;i*i*i<=n;++i)
			for(j=0;j*(j+1)*(j+2)/6<=n;++j)
				if(i*i*i+j*(j+1)*(j+2)/6<=t)
					n=i*i*i+j*(j+1)*(j+2)/6;
		printf("%d\n",n);
	}
	return 0;
}
