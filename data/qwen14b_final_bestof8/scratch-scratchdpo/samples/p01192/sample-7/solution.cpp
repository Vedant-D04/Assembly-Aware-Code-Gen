#include<cstdio>
using namespace std;
int T=0,n,a[55];
bool flag1,flag2;
int main()
{
	while(scanf("%d",&n),n)
	{
		T++;
		flag1=flag2=false;
		for(int i=1;i<=n;i++)
			scanf("%d",&a[i]);
		int f[1005]={0};
		f[0]=1;
		for(int i=1;i<=n;i++)
			for(int j=a[i];j<=1000;j++)
				f[j]|=f[j-a[i]];
		for(int i=1;i<=1000;i++)
			if(!f[i])
			{
				flag1=true;
				break;
			}
		for(int i=1;i<=999;i++)
			if(f[i]&&f[i+a[n]])
			{
				int num=i/a[n],tmp=i%a[n];
				for(int j=n-1;j>=0&&tmp;j--)
					if(a[j]<=tmp)
					{
						num+=(tmp/a[j]);
						tmp%=a[j];
					}
				if(num>i/a[n])
					flag2=true;
			}
		printf("Case #%d: ",T);
		if(flag1)
			printf("Cannot pay some amount\n");
		else if(flag2)
			printf("Cannot use greedy algorithm\n");
		else
			printf("OK\n");
	}
	return 0;
}
