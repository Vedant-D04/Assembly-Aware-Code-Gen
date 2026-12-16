#include<cstdio>
int s[200005],a,b,c;
int main()
{
	scanf("%d%d",&a,&b);
	for(c=1;c<=a;c++)s[c]=c;
	while(b--)
	{
		scanf("%d",&c);
		int d=s[c];
		for(int e=c;e>1;e--)s[e]=s[e-1];
		s[1]=d;
	}
	for(c=1;c<=a;c++)printf("%d\n",s[c]);
	return 0;
}
