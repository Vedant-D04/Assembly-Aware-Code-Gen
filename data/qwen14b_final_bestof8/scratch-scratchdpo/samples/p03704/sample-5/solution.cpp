#include<cstdio>
int d,n,m,t;
int main()
{
	scanf("%d",&d);
	for(n=1;n<=9;n++)for(m=0;m<=9;m++)for(t=0;t<=9;t++)
		if(n*101+m*10+t==n*1000+d){
			printf("1");
			return 0;
		}
	for(n=1;n<=9;n++)for(m=0;m<=9;m++)for(t=0;t<=9;t++)for(int k=0;k<=9;k++)
		if(n*10001+m*1001+t*101+k*10==n*10000+d){
			printf("2");
			return 0;
		}
	for(n=1;n<=9;n++)for(m=0;m<=9;m++)for(t=0;t<=9;t++)for(int k=0;k<=9;k++)for(int u=0;u<=9;u++)
		if(n*100001+m*10001+t*1001+k*101+u*10==n*100000+d){
			printf("3");
			return 0;
		}
	for(n=1;n<=9;n++)for(m=0;m<=9;m++)for(t=0;t<=9;t++)for(int k=0;k<=9;k++)for(int u=0;u<=9;u++)for(int v=0;v<=9;v++)
		if(n*1000001+m*100001+t*10001+k*1001+u*101+v*10==n*1000000+d){
			printf("4");
			return 0;
		}
	for(n=1;n<=9;n++)for(m=0;m<=9;m++)for(t=0;t<=9;t++)for(int k=0;k<=9;k++)for(int u=0;u<=9;u++)for(int v=0;v<=9;v++)for(int w=0;w<=9;w++)
		if(n*10000001+m*1000001+t*100001+k*10001+u*1001+v*101+w*10==n*10000000+d){
			printf("5");
			return 0;
		}
	for(n=1;n<=9;n++)for(m=0;m<=9;m++)for(t=0;t<=9;t++)for(int k=0;k<=9;k++)for(int u=0;u<=9;u++)for(int v=0;v<=9;v++)for(int w=0;w<=9;w++)for(int x=0;x<=9;x++)
		if(n*100000001+m*10000001+t*1000001+k*100001+u*10001+v*1001+w*101+x*10==n*100000000+d){
			printf("6");
			return 0;
		}
	for(n=1;n<=9;n++)for(m=0;m<=9;m++)for(t=0;t<=9;t++)for(int k=0;k<=9;k++)for(int u=0;u<=9;u++)for(int v=0;v<=9;v++)for(int w=0;w<=9;w++)for(int x=0;x<=9;x++)for(int y=0;y<=9;y++)
		if(n*1000000001+m*100000001+t*10000001+k*1000001+u*100001+v*10001+w*1001+x*101+y*10==n*1000000000+d){
			printf("7");
			return 0;
		}
	for(n=1;n<=9;n++)for(m=0;m<=9;m++)for(t=0;t<=9;t++)for(int k=0;k<=9;k++)for(int u=0;u<=9;u++)for(int v=0;v<=9;v++)for(int w=0;w<=9;w++)for(int x=0;x<=9;x++)for(int y=0;y<=9;y++)for(int z=0;z<=9;z++)
		if(n*10000000001+m*1000000001+t*100000001+k*10000001+u*1000001+v*100001+w*10001+x*1001+y*101+z*10==n*10000000000+d){
			printf("8");
			return 0;
		}
	printf("0");
	return 0;
}
