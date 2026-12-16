#include <cstdio>

int main(){
	int M,D;
	scanf("%d%d",&M,&D);
	int ans=0;
	for(int i=1;i<=M;i++){
		for(int j=10;j<=D;j++){
			int d1=j/10,d2=j%10;
			if(d1>=2 && d2>=2 && d1*d2==i){
				ans++;
			}
		}
	}
	printf("%d\n",ans);
	return 0;
}
