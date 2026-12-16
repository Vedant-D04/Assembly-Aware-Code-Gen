#include <cstdio>
int N,A,B,i,x,tot,cha;
int main(){
	scanf("%d",&N);
	for(i=1;i<=N;++i){
		scanf("%d%d",&x,&t);
		A+=x;B+=t;
		if(x<t){cha++;tot+=t-x;}
	}
	if(B>A+tot)puts("-1");
	else printf("%d",cha);
	return 0;
}
