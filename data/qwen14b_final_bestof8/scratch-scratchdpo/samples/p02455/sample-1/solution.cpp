#include<cstdio>
int s[1000001],t=0;
main(){
	int i,j,x;scanf("%d",&i);
	while(i--){
		scanf("%d%d",&j,&x);
		if(j==0)printf("%d\n",++s[x]>0?t+1:t++);
		else printf("%d\n",s[x]);
	}
}
