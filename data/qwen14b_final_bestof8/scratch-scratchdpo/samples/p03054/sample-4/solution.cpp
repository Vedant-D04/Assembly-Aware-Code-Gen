#include <stdio.h>
using namespace std;
int main(){
	int H,W,N,sr,sc;
	char S[200002],T[200002];
	scanf("%d%d%d",&H,&W,&N);
	scanf("%d%d%s%s",&sr,&sc,S,T);
	for(int i=0;i<N;i++){
		if(sr==1&&T[i]=='U'){
			printf("NO\n");
			return 0;
		}
		if(sr==H&&T[i]=='D'){
			printf("NO\n");
			return 0;
		}
		if(sc==1&&T[i]=='L'){
			printf("NO\n");
			return 0;
		}
		if(sc==W&&T[i]=='R'){
			printf("NO\n");
			return 0;
		}
	}
	for(int i=0;i<N;i++){
		if(sr==1&&S[i]=='U'){
			printf("NO\n");
			return 0;
		}
		if(sr==H&&S[i]=='D'){
			printf("NO\n");
			return 0;
		}
		if(sc==1&&S[i]=='L'){
			printf("NO\n");
			return 0;
		}
		if(sc==W&&S[i]=='R'){
			printf("NO\n");
			return 0;
		}
	}
	printf("YES\n");
	return 0;
}
