#include<cstdio>
#include<algorithm>
using namespace std;
char s[100005];
int main(){
	int n,cntp=0,ans=0;
	scanf("%s",s);
	n=strlen(s);
	for(int i=0;i<n;i++){
		if(s[i]=='g'){
			cntp++;
			ans=max(ans,cntp-(n-i-1));
		}
		else ans=max(ans,cntp-(n-i));
	}
	printf("%d\n",ans);
	return 0;
}
