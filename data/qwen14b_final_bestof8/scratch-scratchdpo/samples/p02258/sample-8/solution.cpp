#include<cstdio>
int R[200000],n,minv=-2147483648;
int main()
{
	int ans=-1;
	scanf("%d",&n);
	for(int i=0;i<n;i++)
	{
		scanf("%d",&R[i]);
		ans=R[i]-minv>ans?R[i]-minv:ans;
		minv=minv>R[i]?R[i]:minv;
	}
	printf("%d",ans);
}
