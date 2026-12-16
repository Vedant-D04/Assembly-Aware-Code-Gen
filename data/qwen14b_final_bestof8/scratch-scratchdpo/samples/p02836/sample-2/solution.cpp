#include<cstdio>
char s[105];
int main(){
	int len,ans=0;
	scanf("%s",s);
	len=strlen(s);
	for(int i=0;i<len/2;i++)
		if(s[i]!=s[len-i-1]) ans++;
	printf("%d\n",ans);
	return 0;
}
