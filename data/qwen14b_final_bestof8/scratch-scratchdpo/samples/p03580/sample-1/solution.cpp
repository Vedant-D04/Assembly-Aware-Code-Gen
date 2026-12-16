#include<cstdio>
int n,x,y,ans;
char c;
int main(){
	scanf("%d%c",&n,&c);
	for(int i=1;i<=n;++i){
		x=y;y=0;
		while(c=='0'&&i<=n)scanf("%c",&c),++y;
		while(c=='1'&&i<=n)scanf("%c",&c),++x;
		ans+=(x-1)/2+y;
	}
	printf("%d\n",ans);
	return 0;
}
