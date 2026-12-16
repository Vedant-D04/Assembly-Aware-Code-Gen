#include<cstdio>
using namespace std;
char s[500005];
int main()
{
	int n,x=0,y=0;
	scanf("%d%s",&n,s);
	for(int i=0;i<n;i++)
		if(s[i]=='0')
			y=max(x,y+1),x=0;
		else
			x++;
	printf("%d",y);
}
