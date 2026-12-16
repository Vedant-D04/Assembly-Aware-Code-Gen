#include<stdio.h>
int main(){
	long long h,w,n,x,y;
	scanf("%lld%lld%lld",&h,&w,&n);
	scanf("%lld%lld",&x,&y);
	char s[n],t[n];
	scanf("%s",s);
	scanf("%s",t);
	for(long long i=0;i<n;i++){
		if(s[i]=='U'){
			x--;
		}
		else if(s[i]=='D'){
			x++;
		}
		else if(s[i]=='L'){
			y--;
		}
		else if(s[i]=='R'){
			y++;
		}
		if(x<1||x>h||y<1||y>w){
			printf("YES");
			return 0;
		}
		if(t[i]=='U'){
			x--;
		}
		else if(t[i]=='D'){
			x++;
		}
		else if(t[i]=='L'){
			y--;
		}
		else if(t[i]=='R'){
			y++;
		}
		if(x<1||x>h||y<1||y>w){
			printf("YES");
			return 0;
		}
	}
	printf("NO");
	return 0;
}
