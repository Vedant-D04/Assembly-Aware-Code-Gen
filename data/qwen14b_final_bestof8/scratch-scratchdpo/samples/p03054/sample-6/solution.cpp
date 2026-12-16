#include <cstdio>
using namespace std;
int h,w,n,x,y;
char s[200005],t[200005];
int main(){
	scanf("%d%d%d%d%d",&h,&w,&n,&x,&y);
	scanf("%s%s",s,t);
	for(int i=0;i<n;i++){
		if(x==1&&s[i]=='U')goto out;
		if(x==h&&s[i]=='D')goto out;
		if(y==1&&s[i]=='L')goto out;
		if(y==w&&s[i]=='R')goto out;
		if(x==1&&t[i]=='U')goto out;
		if(x==h&&t[i]=='D')goto out;
		if(y==1&&t[i]=='L')goto out;
		if(y==w&&t[i]=='R')goto out;
		if(s[i]=='U')x--;
		else if(s[i]=='D')x++;
		else if(s[i]=='L')y--;
		else y++;
	}
	printf("YES");
	return 0;
	out:
	printf("NO");
	return 0;
}
