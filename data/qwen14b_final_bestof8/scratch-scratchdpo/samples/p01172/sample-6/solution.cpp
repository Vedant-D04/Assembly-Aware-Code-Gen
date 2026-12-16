#include <cstdio>
#define MAXDIV 1000000
#define MAXREM (MAXDIV*10)
int divs[MAXREM+1];
int main(){
	int x,y;
	while(scanf("%d%d",&x,&y),x||y){
		int quot=0,rem=x;
		int loop_start=-1,loop_len=0;
		for(int i=0;rem&&i<MAXREM;i++){
			divs[i]=rem;
			rem*=10;
			if(divs[i]>=y){
				quot++;
				rem-=y;
			}
			for(int j=0;j<i;j++){
				if(divs[j]==divs[i]){
					loop_start=j;
					loop_len=i-j;
					break;
				}
			}
			if(loop_start>=0)break;
		}
		printf("%d %d\n",quot-loop_start,loop_len);
	}
	return 0;
}
