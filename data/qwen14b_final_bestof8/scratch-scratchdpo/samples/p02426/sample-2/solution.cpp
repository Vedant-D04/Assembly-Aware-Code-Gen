#include <cstdio>
using namespace std;

unsigned long long state = 0;
unsigned long long masks[10];

int main(){
	int n;
	scanf("%d",&n);
	for(int i=0;i<n;i++){
		masks[i]=0;
		int k;
		scanf("%d",&k);
		for(int j=0;j<k;j++){
			int b;
			scanf("%d",&b);
			masks[i] |= (1LL<<b);
		}
	}

	int q;
	scanf("%d",&q);
	for(int i=0;i<q;i++){
		int op,m;
		scanf("%d%d",&op,&m);
		switch(op){
			case 0:
				printf("%lld\n",(state>>m)&1);
				break;
			case 1:
				state |= masks[m];
				break;
			case 2:
				state &= ~masks[m];
				break;
			case 3:
				state ^= masks[m];
				break;
			case 4:
				if((state & masks[m])==masks[m]) printf("1\n");
				else printf("0\n");
				break;
			case 5:
				if(state & masks[m]) printf("1\n");
				else printf("0\n");
				break;
			case 6:
				if((state & masks[m])==0) printf("1\n");
				else printf("0\n");
				break;
			case 7:
				printf("%lld\n",__builtin_popcountll(state & masks[m]));
				break;
			case 8:
				printf("%lld\n",state & masks[m]);
				break;
		}
	}
}
