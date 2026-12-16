#include <cstdio>
int main(){
	int n;
	char s[50];
	scanf("%d %s",&n,s);
	int ans=0;
	for(int i=0;i<n-2;++i){
		if(s[i]=='A'&&s[i+1]=='B'&&s[i+2]=='C') ++ans;
	}
	printf("%d\n",ans);
	return 0;
}
