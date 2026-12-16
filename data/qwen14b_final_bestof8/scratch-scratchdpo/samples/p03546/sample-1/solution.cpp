#include<cstdio>
int h,w,mp[10][10],a[200][200];
int main()
{
	scanf("%d%d",&h,&w);
	for(int i=0;i<=9;i++)
		for(int j=0;j<=9;j++)
			scanf("%d",&mp[i][j]);
	for(int i=0;i<h;i++)
		for(int j=0;j<w;j++)
			scanf("%d",&a[i][j]);
	int ans=0;
	for(int i=0;i<h;i++)
		for(int j=0;j<w;j++)
			if(a[i][j]!=-1)
				ans+=mp[a[i][j]][1];
	printf("%d\n",ans);
	return 0;
}
