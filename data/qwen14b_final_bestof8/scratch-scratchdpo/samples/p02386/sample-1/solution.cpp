#include<cstdio>
int t,n,a,b,c,d,e,f;
bool s[1001];
int main()
{
	scanf("%d",&t);
	while(t--)
	{
		scanf("%d%d%d%d%d%d",&a,&b,&c,&d,&e,&f);
		n=a*1000+b*100+c*10+d*1000+e*10+f;
		if(s[n])
			printf("No\n"),exit(0);
		else
			s[n]=1;
	}
	printf("Yes\n");
	return 0;
}
