#include <cstdio>
#include <cstring>

char s[10];

int main()
{
	scanf("%s",s);
	int n=strlen(s),ans=0;
	for(int i=0;i<n;++i)
	{
		int len=0;
		for(int j=i;j<n;++j)
			if(s[j]=='A'||s[j]=='C'||s[j]=='G'||s[j]=='T') ++len;
			else break;
		ans=(ans>len)?ans:len;
	}
	printf("%d\n",ans);
	return 0;
}
