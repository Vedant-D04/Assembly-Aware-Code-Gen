#include<stdio.h>
int main(){
	int M,D;
	scanf("%d%d",&M,&D);
	int ans=0;
	for(int i=2;i<=M;i++){
		for(int j=2;j<=D/10;j++){
			if(i==j*(D/10%10)){
				ans++;
			}
		}
	}
	printf("%d",ans);
	return 0;
}
