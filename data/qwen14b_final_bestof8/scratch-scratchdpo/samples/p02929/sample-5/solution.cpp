#include<cstdio>
#include<algorithm>
#define LL long long
using namespace std;
const int mod=1e9+7;
int n;
char s[200005];
int main(){
	scanf("%d",&n);
	scanf("%s",s+1);
	int b=0,w=0;
	for(int i=1;i<=2*n;i++) if(s[i]=='B') b++;
		else w++;
	if(b!=w){
		printf("0");
		return 0;
	}
	int ans=1;
	for(int i=1;i<=n;i++){
		ans=(LL)ans*i%mod;
	}
	printf("%d",ans);
	return 0;
}
