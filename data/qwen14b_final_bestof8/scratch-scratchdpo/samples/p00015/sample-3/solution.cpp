#include<cstdio>
#include<algorithm>
#include<cstring>
using namespace std;
char a[110],b[110];
int c[300];
int main()
{
	int n,i,j,lena,lenb,t;
	scanf("%d",&n);
	while(n--)
	{
		scanf("%s%s",a,b);
		lena=strlen(a);
		lenb=strlen(b);
		memset(c,0,sizeof(c));
		t=0;
		for(i=lena-1,j=lenb-1;i>=0||j>=0;i--,j--)
		{
			if(i<0)c[t]+=(b[j]-'0');
			else if(j<0)c[t]+=(a[i]-'0');
			else c[t]+=(a[i]-'0')+(b[j]-'0');
			c[t+1]=c[t]/10;
			c[t]%=10;
			t++;
		}
		if(c[t]>0)t++;
		if(t>80)printf("overflow\n");
		else
		{
			for(i=t-1;i>=0;i--)printf("%d",c[i]);
			printf("\n");
		}
	}
	return 0;
}
