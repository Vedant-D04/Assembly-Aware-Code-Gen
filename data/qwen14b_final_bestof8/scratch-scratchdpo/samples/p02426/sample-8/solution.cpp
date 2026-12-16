#include<cstdio>
using namespace std;
typedef unsigned long long ull;
int main(){
	ull M[10],N=0,Q;
	int n,m,q,i,k;
	scanf("%d",&n);
	for(i=0;i<n;i++){
		M[i]=0;
		scanf("%d",&k);
		while(k--){
			scanf("%d",&m);
			M[i]|=(1ULL<<m);
		}
	}
	scanf("%d",&q);
	while(q--){
		scanf("%d%d",&k,&m);
		if(k==0){
			if(N&(1ULL<<m)) printf("1\n");
			else printf("0\n");
		}else if(k==1) N|=M[m];
		else if(k==2) N&=~M[m];
		else if(k==3) N^=M[m];
		else if(k==4){
			if((N&M[m])==M[m]) printf("1\n");
			else printf("0\n");
		}else if(k==5){
			if((N&M[m])) printf("1\n");
			else printf("0\n");
		}else if(k==6){
			if(!(N&M[m])) printf("1\n");
			else printf("0\n");
		}else if(k==7){
			printf("%d\n",__builtin_popcountll(N&M[m]));
		}else{
			printf("%llu\n",N&M[m]);
		}
	}
	return 0;
}
