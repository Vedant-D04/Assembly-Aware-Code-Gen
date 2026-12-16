#include<cstdio>
int n;
int c[100005];
int a,b;
int main()
{
	scanf("%d",&n);
	while(n--)
	{
		scanf("%d",&a);
		++c[a-1]; ++c[a]; ++c[a+1];
	}
	for(a=0,b=0;a<100005;++a)
		if(b<c[a]) b=c[a];
	printf("%d",b);
}
