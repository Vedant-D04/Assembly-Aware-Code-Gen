#include <cstdio>
#define ll long long
int R,C,N,r,c;
ll a,x[100010],y[100010];
int main(){
	scanf("%d%d%d",&R,&C,&N);
	while(N--){
		scanf("%d%d%lld",&r,&c,&a);
		x[(r+c)&1]^=a;
		y[r&1]^=a;
	}
	if(x[0]==x[1] && y[0]==y[1])puts("Yes");
	else puts("No");
}
