#include<cstdio>
using namespace std;
char s[200002];
int n,l,r,ans[26];
int main(){
	scanf("%s%d%d",s+1,&l,&r);
	n=strlen(s+1);
	for(int i=1;i<=n/2;i++)
		ans[s[i]-'a']++;
	int T=l/n,r1=r%n;
	if(r1==0)r1=n;
	int t=T*(r1-l+1);
	for(int i=l;i<=r1;i++)
		ans[s[i]-'a']++;
	for(int i=1;i<=26;i++)
		ans[i-1]*=T;
	for(int i=1;i<=n/2;i++)
		ans[s[i+n/2]-'a']+=t;
	for(int i=1;i<=26;i++)
		printf("%d ",ans[i-1]);
	return 0;
}
