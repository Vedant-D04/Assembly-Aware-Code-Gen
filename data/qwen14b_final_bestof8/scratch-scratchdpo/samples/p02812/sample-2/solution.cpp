#include<cstdio>
using namespace std;
char s[55];
int n;
int main(){
	scanf("%d%s",&n,s);
	int ans=0;
	for(int i=0;i<n-2;++i)
		if(s[i]=='A'&&s[i+1]=='B'&&s[i+2]=='C')++ans;
	printf("%d",ans);
	return 0;
}
