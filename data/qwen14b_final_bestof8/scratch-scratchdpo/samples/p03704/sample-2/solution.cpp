#include <cstdio>
using namespace std;
int main(){
	int D;scanf("%d",&D);
	int ans=0;
	for(int i=1;i<1000000000;i++){
		int x=i,Dx=D;
		int rx=0;
		while(x>0){
			rx=rx*10+x%10;
			x/=10;
		}
		if(rx==i+D)ans++;
	}
	printf("%d\n",ans);
}
