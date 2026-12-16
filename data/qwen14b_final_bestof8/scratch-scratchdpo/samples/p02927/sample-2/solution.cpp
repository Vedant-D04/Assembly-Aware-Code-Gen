#include <cstdio>
int main(){
	int m,d;
	scanf("%d%d",&m,&d);
	int ans=0;
	for(int i=2;i<=m;i++){
		int x=i%10,y=i/10;
		if(x*y>=10&&x*y<=d)ans++;
	}
	printf("%d\n",ans);
	return 0;
}
