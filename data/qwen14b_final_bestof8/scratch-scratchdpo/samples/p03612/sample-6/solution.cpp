#include <cstdio>
using namespace std;
int main(){
	int N;
	scanf("%d",&N);
	int a[N];
	for(int i=0;i<N;i++)scanf("%d",a+i);
	long long cnt=0;
	for(int i=0;i<N-1;i++){
		if(a[i]==i+1){
			cnt++;
			a[i]=a[i+1];
			a[i+1]=i+1;
		}
	}
	for(int i=0;i<N;i++)if(a[i]==i+1)cnt--;
	printf("%lld\n",cnt);
	return 0;
}
