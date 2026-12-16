#include<cstdio>
using namespace std;
int r,c,n,x,y;
char s[200005],t[200005];
int main(){
	scanf("%d%d%d%d%d",&r,&c,&n,&x,&y);
	scanf("%s%s",s,t);
	for(int i=0;i<n;++i){
		if(s[i]=='U'){
			x--;
			if(x<=0)goto no;
		}
		else if(s[i]=='D'){
			x++;
			if(x>r)goto no;
		}
		else if(s[i]=='L'){
			y--;
			if(y<=0)goto no;
		}
		else{
			y++;
			if(y>c)goto no;
		}
		
		if(t[i]=='U'){
			x--;
			if(x<=0)goto no;
		}
		else if(t[i]=='D'){
			x++;
			if(x>r)goto no;
		}
		else if(t[i]=='L'){
			y--;
			if(y<=0)goto no;
		}
		else{
			y++;
			if(y>c)goto no;
		}
	}
	puts("YES");
	return 0;
no:
	puts("NO");
	return 0;
}
