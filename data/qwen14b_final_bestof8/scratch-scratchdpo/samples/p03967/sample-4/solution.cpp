#include <cstdio>
using namespace std;
int n,x,y,t,ans,a,b;
char s[100010];
int main(){
	scanf("%s",s+1);
	n=strlen(s+1);
	for(int i=n;i>0;--i){
		if(s[i]=='p'){
			if(a>=b+1){
				++b;++t;
			}else{
				++x;++a;
			}
		}else{
			if(b>=a){
				++a;++t;
			}else{
				++y;++b;
			}
		}
	}
	ans=x-y;
	printf("%d\n",ans);
	return 0;
}
