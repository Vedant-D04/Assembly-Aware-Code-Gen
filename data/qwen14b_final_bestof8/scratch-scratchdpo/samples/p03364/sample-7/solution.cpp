#include<cstdio>
int n,a,b,c,d;
char s[300][301];
int main()
{
	scanf("%d",&n);
	for(int i=0;i<n;++i)
		scanf("%s",s[i]);
	for(a=0;a<n;++a)
		for(b=0;b<n;++b)
		{
			c=0;
			for(int i=0;i<n;++i)
				for(int j=0;j<n;++j)
					if(s[(i+a)%n][(j+b)%n]!=s[(i+j)%n][(i-j+n)%n])
					{
						c=1;
						break;
					}
			if(!c)
				d++;
		}
	printf("%d\n",d);
	return 0;
}
