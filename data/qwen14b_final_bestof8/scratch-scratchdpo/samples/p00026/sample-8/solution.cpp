#include<cstdio>
int f[11][11],a,b,c,maxx=0;
char ch;
main()
{
	while(scanf("%d%c%d%c%d",&a,&ch,&b,&ch,&c)!=EOF)
		for(int i=a-2;i<=a+2;i++)
			if(i>=0&&i<=9)
				for(int j=b-2;j<=b+2;j++)
					if(j>=0&&j<=9)
						if(abs(a-i)+abs(b-j)<c+1)f[i][j]++;
	for(int i=0;i<10;i++)
		for(int j=0;j<10;j++)
		{
			maxx=max(maxx,f[i][j]);
			if(f[i][j]==0)printf("%d\n",i*10+j+1);
		}
	printf("%d",maxx);
}
