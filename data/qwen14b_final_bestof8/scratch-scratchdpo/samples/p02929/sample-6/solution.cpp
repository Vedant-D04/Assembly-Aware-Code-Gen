#include <cstdio>
#include <cstring>

using namespace std;

int n;
char s[100010];
long long ans;

int main(){
	scanf("%d%s",&n,s);
	for(int i=0;i<n;i++){
		if(s[i]=='B'&&s[n+i]=='W'){
			ans=ans*2+1;
			ans%=1000000007;
		}
		else if(s[i]=='W'&&s[n+i]=='B'){
			ans=ans*2;
			ans%=1000000007;
		}
		else if(s[i]==s[n+i]&&s[i]=='B'){
			printf("0\n");
			return 0;
		}
	}
	printf("%lld\n",ans);
	return 0;
}
