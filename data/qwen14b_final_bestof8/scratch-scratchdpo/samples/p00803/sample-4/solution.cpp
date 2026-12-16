#include<cstdio>
int main(){
	int x,ans=0;
	while(scanf("%d",&x)&&x){
		int y=ans+1;
		while(y*y*y<=x)y++;
		y--;
		x-=y*y*y;
		int t=0;
		while(t*(t+1)*(t+2)/6<=x)t++;
		t--;
		ans=y*y*y+t*(t+1)*(t+2)/6;
		printf("%d\n",ans);
	}
	return 0;
}
