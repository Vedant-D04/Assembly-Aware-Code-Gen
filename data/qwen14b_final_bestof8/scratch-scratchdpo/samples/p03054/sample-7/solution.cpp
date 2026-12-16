#include<cstdio>
int h,w,n,sx,sy,tx,ty,x,y,lx,ly;
char s[200005],t[200005];
bool ok;
int main(){
	scanf("%d%d%d%d%d%c%d%d",&h,&w,&n,&sx,&sy,&s[0],&tx,&ty);
	s[n]=t[n]=0;
	for(x=sx,y=sy,lx=sx,ly=sy;x>1||y>1||x<h||y<w;x+=s[i]=='U'?-1:s[i]=='D'?1:0,y+=s[i]=='L'?-1:s[i]=='R'?1:0,i++){
		if(i>=n||x<1||y<1||x>h||y>w){puts("NO");return 0;}
		if(s[i]!=t[i]){
			if(ok)goto end;
			ok=1;
		}
		else{
			if(ok){
				lx=x;
				ly=y;
				ok=0;
			}
		}
	}
end:
	for(x=tx,y=ty;x>1||y>1||x<h||y<w;x+=t[i]=='U'?-1:t[i]=='D'?1:0,y+=t[i]=='L'?-1:t[i]=='R'?1:0,i++){
		if(i>=n||x<1||y<1||x>h||y>w){puts("YES");return 0;}
		if(s[i]!=t[i]){
			if(x==lx&&y==ly)goto end2;
		}
	}
end2:
	puts("NO");
}
