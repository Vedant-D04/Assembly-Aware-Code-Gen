#include<cstdio>
using namespace std;
int n,m,x,y,d,a,b,c;
int main(){
	scanf("%d%d",&n,&m);
	for(int i=0;i<m;++i){
		scanf("%d%d%d",&x,&y,&d);
		a=x-1;b=y-1;
		c=a+100000*b;
		if(i==0){a=c;}else{
			if(c!=a){printf("No");return 0;}
		}
	}
	printf("Yes");
	return 0;
}
