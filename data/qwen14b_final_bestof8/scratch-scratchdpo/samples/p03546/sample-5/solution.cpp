#include<cstdio>
using namespace std;
int h,w,a[201][201],c[10][10];
int main()
{
	int i,j,s=0;
	scanf("%d%d",&h,&w);
	for(i=0;i<10;i++)
		for(j=0;j<10;j++)
			scanf("%d",c[i]+j);
	for(i=1;i<=h;i++)
		for(j=1;j<=w;j++){
			scanf("%d",&a[i][j]);
			if(a[i][j]>=0)
				s+=c[a[i][j]][1];
		}
	printf("%d\n",s);
	return 0;
}
