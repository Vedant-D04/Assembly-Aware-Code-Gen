#include<cstdio>
int N,x=1,y=1,z;
char c;
main(){
	for(scanf("%d%s",&N,&c);c;c=getchar()){
		if(c=='a')z=x;
		else z=y;
		x=(x+y)%1000000007,y=z;
	}
	printf("%d",x);
}
