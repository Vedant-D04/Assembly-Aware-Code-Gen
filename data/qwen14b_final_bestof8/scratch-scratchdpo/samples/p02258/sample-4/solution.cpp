#include<cstdio>
int r[200000],minr=1e9;
main()
{
	int n,maxp=-1;
	scanf("%d",&n);
	for(int i=0;i<n;++i)
	{
		scanf("%d",r+i);
		if(r[i]<minr) minr=r[i];
		else if(r[i]-minr>maxp) maxp=r[i]-minr;
	}
	printf("%d\n",maxp);
}
