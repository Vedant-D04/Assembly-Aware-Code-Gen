#include<cstdio>
#define N 110
int n,k,a,b[N][N],x[N];
main()
{
	for(;scanf("%d%d",&n,&k),n||k;
	{
		for(int i=1;i<=k;i++)scanf("%d",&a),x[i]=a;
		for(int i=1;i<=n;i++)
			for(int j=1;j<=k;j++)scanf("%d",&b[i][j]);
		int t=1;
		while(t)
		{
			t=0;
			for(int i=1;i<=k;i++)
				if(x[i]<0)for(int j=1;j<=n;j++)
					if(b[j][i]&&x[i]+b[j][i]>=0)
					{
						for(int l=1;l<=k;l++)x[l]+=b[j][l];
						t=1;break;
					}
		}
		for(int i=1;i<=k;i++)if(x[i]<0){printf("No\n");break;}
		else printf("Yes\n");
	}
}
