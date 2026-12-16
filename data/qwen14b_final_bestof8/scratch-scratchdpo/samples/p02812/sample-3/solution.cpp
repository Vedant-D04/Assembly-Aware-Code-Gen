#include<cstdio>
int n;
char s[60];
int main(){
	scanf("%d%s",&n,s+1);
	int ans=0;
	for(int i=1;i<=n-2;i++)
		if(s[i]=='A'&&s[i+1]=='B'&&s[i+2]=='C')ans++;
	printf("%d\n",ans);
	return 0;
}
