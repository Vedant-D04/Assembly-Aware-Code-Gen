#include<cstdio>
int main()
{
	int D;
	scanf("%d",&D);
	int i=1,j,D2=D,flag=1;
	while(D2)
	{
		D2/=10;
		j++;
	}
	for(i=1;i<=j-1;i++)
	{
		if((D%i==0)&&(D/i)<10)
			flag*=2;
	}
	printf("%d",flag);
}
