#include<cstdio>
using namespace std;
int h,w,n,x,y,l=0,r=0,u=0,d=0;
char s[200000+5],t[200000+5];
main(){
	scanf("%d%d%d%d%d",&h,&w,&n,&x,&y);
	scanf("%s%s",s,t);
	for(int i=0;i<n;++i){
		if(s[i]=='L')--l;
		else if(s[i]=='R')++r;
		else if(s[i]=='U')--u;
		else ++d;
		if(t[i]=='L')--l;
		else if(t[i]=='R')++r;
		else if(t[i]=='U')--u;
		else ++d;
	}
	if(l+x<=0 || r+x>=w+1 || u+y<=0 || d+y>=h+1)puts("NO");
	else puts("YES");
}
