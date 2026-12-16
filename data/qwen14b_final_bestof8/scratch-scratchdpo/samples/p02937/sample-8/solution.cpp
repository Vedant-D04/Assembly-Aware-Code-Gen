#include <cstdio>
using namespace std;
char s[100005],t[100005];
int main(){
	int ls,lt;
	scanf("%d%d",&ls,&lt);
	for(int i=0;i<ls;i++) scanf(" %c",s+i);
	for(int i=0;i<lt;i++) scanf(" %c",t+i);
	int j=0;
	long long ans=0;
	for(int i=0;i<ls&&j<lt;i++){
		if(s[i]==t[j]) j++;
		ans++;
	}
	if(j<lt) printf("-1\n");
	else printf("%lld\n",ans*(lt+ls-1)/ls);
}
