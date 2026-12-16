#include<cstdio>
#include<cstring>
using namespace std;

int a[13];
char c[13];

int main(){
	while(scanf("%d%s",&a[0],c),a[0]){
		int len=strlen(c);
		for(int i=1;i<=len;++i){
			if(c[i-1]>='A')a[i]=c[i-1]-'A'+10;
			else a[i]=c[i-1]-'0';
		}
		int ans=0;
		for(int i=a[0];i>1;--i){
			int cnt=0;
			for(int j=1;j<=len;++j){
				cnt+=a[j]/i;
				a[j]/=i;
			}
			ans+=cnt;
		}
		printf("%d\n",ans);
	}
}
