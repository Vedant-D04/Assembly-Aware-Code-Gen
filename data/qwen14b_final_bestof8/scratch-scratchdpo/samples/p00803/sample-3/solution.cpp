#include<cstdio>
int m[151201];
int main()
{
	int i,j,k=1;
	for(i=1;i<=151200;i++)
	{
		j=i*i*i;
		if(j>151200)break;
		m[j]=1;
	}
	k=1;
	for(i=1;i<=151200;i++)
	{
		j=i*(i+1)*(i+2)/6;
		if(j>151200)break;
		for(k=1;k<=151200;k++)
		{
			if(k+j>151200)break;
			m[k+j]=1;
		}
	}
	while(scanf("%d",&i)!=EOF)
	{
		if(i==0)break;
		while(m[i]==0)i--;
		printf("%d\n",i);
	}
	return 0;
}
