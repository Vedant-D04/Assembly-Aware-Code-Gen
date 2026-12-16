#include<cstdio>
using namespace std;
int main()
{
	char str[1005],pat[1005];
	scanf("%s%s",str,pat);
	int lens=strlen(str),lenp=strlen(pat);
	for(int i=0;i<lens-lenp+1;i++)
	{
		bool f=true;
		for(int j=0;j<lenp;j++)
		{
			if(str[i+j]!=pat[j])
			{
				f=false;
				break;
			}
		}
		if(f)printf("%d\n",i);
	}
	return 0;
}
