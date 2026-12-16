#include<cstdio>
char s[55];
int main(){
	int n;
	scanf("%d%s",&n,s);
	int ans=0;
	for(int i=0;i<=n-3;i++)
		ans+=(s[i]=='A'&&s[i+1]=='B'&&s[i+2]=='C');
	printf("%d\n",ans);
	return 0;
}
