#include<cstdio>
using namespace std;
int AN,BN,R,i,j,x,y,a,b,c,d;
int main(){
	while(1){
		scanf("%d%d%d",&AN,&BN,&R);
		if(AN==0 && BN==0 && R==0)break;
		int t=0;
		for(i=0;i<AN;i++){
			scanf("%d%d",&x,&y);
			for(j=0;j<BN;j++){
				scanf("%d%d",&a,&b);
				c=x-a; d=y-b;
				if(c*c+d*d<=4*R*R)t++;
			}
		}
		printf("%d\n",t);
	}
	return 0;
}
