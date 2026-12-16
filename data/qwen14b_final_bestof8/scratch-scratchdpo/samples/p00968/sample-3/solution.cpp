#include<cstdio>
#include<algorithm>
#include<cstring>
using namespace std;
char s[1005][10];
int n,m;
bool comp(char*a,char*b)
{
	int i=0,j=0;
	while(a[i]&&b[j])
	{
		if(a[i]=='0'||b[j]=='0')
		{
			if(isdigit(a[i])&&isdigit(b[j]))return a[i]<b[j];
			return !isdigit(a[i]);
		}
		if(isdigit(a[i])!=isdigit(b[j]))return isdigit(a[i]);
		if(a[i]!=b[j])return a[i]<b[j];
		i++;j++;
	}
	if(!a[i]&&!b[j])return 0;
	return !a[i];
}
int main()
{
	scanf("%d",&n);
	for(int i=0;i<=n;i++)scanf("%s",s[i]);
	m=n--;
	for(int i=0;i<m;i++)
		if(comp(s[i+1],s[0]))printf("-\n");
		else printf("+\n");
	return 0;
}
