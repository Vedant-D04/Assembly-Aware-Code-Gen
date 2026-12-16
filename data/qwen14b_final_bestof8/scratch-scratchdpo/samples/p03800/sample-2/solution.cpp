#include <cstdio>
char s[100005];
int n;
int main(){
	scanf("%d%s",&n,s);
	int t=(s[0]=='o');
	if(s[n-1]!=s[0])t=!t;
	for(int i=0;i<n;i++){
		if(s[i]==(t^=1)+'0')printf("W");
		else printf("S");
	}
	return 0;
}
