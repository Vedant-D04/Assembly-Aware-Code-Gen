#include<cstdio>
int main()
{
	int t=1;
	int a[200];
	while(scanf("%d",&a[t]),a[t])
		t++;
	for(int i=1;i<t;i++)
		for(int j=0;j<54;j++)
			for(int k=0;k<97;k++)
				if(j*j*j+k*(k+1)*(k+2)/6>a[i])
				{
					a[i]=j*j*j+(k-1)*(k)*(k+1)/6;
					break;
				}
	for(int i=1;i<t;i++)
		printf("%d\n",a[i]);
	return 0;
}
