#include <cstdio>
char s[101];
int main(){
	scanf("%s",s);
	int len=strlen(s),ans=0;
	for(int i=0;i<len/2;++i){
		if(s[i]!=s[len-i-1]) ++ans;
	}
	printf("%d\n",ans);
	return 0;
}
