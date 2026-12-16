#include<cstdio>
int n,m,a[12],b[13],f[13],t;
char ch[15];
int main()
{
	while (scanf("%d%s",&n,ch),n)
	{
		m=0;
		for (int i=0;ch[i];i++)
			if (ch[i]<='9') m=m*n+ch[i]-'0';
			else m=m*n+ch[i]-'A'+10;
		t=0;
		for (int i=2;i<=m;i++)
		{
			int j=i;
			for (int k=2;k*k<=j;k++)
				if (!(j%k))
				{
					a[t++]=k;
					while (!(j%k)) j/=k;
				}
			if (j>1) a[t++]=j;
		}
		for (int i=0;i<t;i++) b[a[i]]++;
		f[0]=1;
		for (int i=0;i<n;i++)
		{
			int x=0;
			for (int j=0;j<=12;j++)
			{
				x+=b[j]*f[j];
				f[j]=x%10;
				x/=10;
			}
		}
		x=0;
		for (int j=0;j<=12;j++) if (f[j]) break; else x++;
		printf("%d\n",x);
	}
	return 0;
}
