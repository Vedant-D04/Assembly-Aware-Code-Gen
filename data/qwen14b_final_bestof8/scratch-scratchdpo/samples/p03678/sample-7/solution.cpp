#include <cstdio>
#include <cstring>
using namespace std;
#define LL long long
char s[200005];
LL n,l,r;
int tot[26],tot1[26];
int main(){
	scanf("%s%lld%lld",s+1,&l,&r);
	n=strlen(s+1);
	for(int i=1;i<=n;++i)
		tot[s[i]-'a']++;
	int len=n/2;
	for(int i=1;i<=len;++i)
		tot1[s[len+i]-'a']++;
	for(int i=0;i<26;++i){
		if(tot[i]*2>=n){
			printf("%lld ",(r-l+1)*tot[i]/n);
		}else{
			printf("%lld ",(r-l+1)/n*tot[i]+tot1[i]);
		}
	}
	return 0;
}
