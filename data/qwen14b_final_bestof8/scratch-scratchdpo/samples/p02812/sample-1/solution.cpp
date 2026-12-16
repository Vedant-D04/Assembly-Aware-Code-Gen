#include<cstdio>
char s[55];int n,ans;
int main(){
	scanf("%d%s",&n,s);
	for(int i=0;i<=n-3;i++)
		if(s[i]=='A'&&s[i+1]=='B'&&s[i+2]=='C') ans++;
	printf("%d\n",ans);
	return 0;
}
