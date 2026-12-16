#include <cstdio>
using namespace std;

int main(){
	int M,D;
	scanf("%d %d",&M,&D);
	int ans=0;
	for(int i=1;i<=M;++i)
		for(int j=10;j<=D;++j)
			if(j/10>=2 && j%10>=2 && (j/10)*(j%10)==i) ans++;
	printf("%d",ans);
	return 0;
}
