#include <cstdio>
using namespace std;
int w[1000];
int main(){
	int n;
	scanf("%d",&n);
	for(int i=0;i<n;i++){
		scanf("%d",w+i);
	}
	int ans=0;
	for(int i=0;i<n;i++){
		int minj=i;
		for(int j=i+1;j<n;j++){
			if(w[minj]>w[j]) minj=j;
		}
		ans+=w[i]+w[minj];
		int t=w[i];
		w[i]=w[minj];
		w[minj]=t;
	}
	printf("%d\n",ans);
	return 0;
}
