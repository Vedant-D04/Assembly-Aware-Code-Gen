#include<cstdio>
using namespace std;
int x,y;
int a[2000005];
int main(){
	while(scanf("%d%d",&x,&y),x||y){
		int t=0;
		while(x!=0){
			if(a[x]){
				printf("%d %d\n",t-a[x],t-a[x]);
				break;
			}
			a[x]=++t;
			x*=10;
			if(x<y)printf("0");
			else{
				printf("%d",x/y);
				x%=y;
			}
		}
		if(!x)printf("%d 0\n",t);
	}
	return 0;
}
