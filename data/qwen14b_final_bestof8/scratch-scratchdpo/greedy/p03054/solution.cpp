#include<cstdio>
int h,w,n,x,y;
char s[200005],t[200005];
int main(){
	scanf("%d%d%d%d%d",&h,&w,&n,&x,&y);
	scanf("%s%s",s,t);
	for(int i=0;i<n;i++){
		if(s[i]=='U')x--;
		else if(s[i]=='D')x++;
		else if(s[i]=='L')y--;
		else y++;
		if(x<1||x>h||y<1||y>w){
			printf("NO");
			return 0;
		}
		if(t[i]=='U')x--;
		else if(t[i]=='D')x++;
		else if(t[i]=='L')y--;
		else y++;
		if(x<1||x>h||y<1||y>w){
			printf("NO");
			return 0;
		}
	}
	printf("YES");
	return 0;
}
