#include<cstdio>
int n,i,j;
int main()
{
	scanf("%d",&n);
	for(i=1;i*i<=n;++i)
		if(n%i==0){
			j=n/i;
			break;
		}
	while(j%10==0)
		--j;
	while(i%10==0)
		--i;
	printf("%d\n",j-i+1);
	return 0;
}
