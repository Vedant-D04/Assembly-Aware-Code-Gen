#include <cstdio>
int n,m,q;
int a[100001];
bool b[100001];
int main()
{
	scanf("%d%d%d",&n,&m,&q);
	for (int i=1;i<=q;++i)
	{
		scanf("%d",a+i);
		b[a[i]]=true;
	}
	int k=0;
	for (int i=1;i<=m;++i)
		if (b[i])
			++k;
	if (k==m||k==1)
		printf("Yes");
	else
		printf("No");
	return 0;
}
