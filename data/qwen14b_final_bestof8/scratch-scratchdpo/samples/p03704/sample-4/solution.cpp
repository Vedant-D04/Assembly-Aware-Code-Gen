#include<cstdio>
using namespace std;
int main(){
	int D;
	scanf("%d",&D);
	int ans=0;
	for(int i=1;i<10;i++){
		int s=i;
		for(int j=0;j<8;j++){
			int t=s-D;
			if(t<=0||t%10==0)break;
			s=t*10+i;
			ans++;
		}
	}
	printf("%d\n",ans);
	return 0;
}
