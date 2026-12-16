#include<cstdio>
using namespace std;
unsigned long long st[10];
int main(){
	int n,m,k,t,i,j;
	scanf("%d",&n);
	for(i=0;i<n;i++){
		scanf("%d",&k);
		st[i]=0;
		while(k--){
			scanf("%d",&t);
			st[i]|=(1ull<<t);
		}
	}
	scanf("%d",&m);
	while(m--){
		scanf("%d%d",&k,&j);
		if(k==0){
			printf("%lld\n",((st[j]>>i)&1));
		}else if(k==1){
			st[0]|=st[j];
		}else if(k==2){
			st[0]&=~st[j];
		}else if(k==3){
			st[0]^=st[j];
		}else if(k==4){
			printf("%lld\n",(st[0]|st[j])==st[j]);
		}else if(k==5){
			printf("%lld\n",st[0]&st[j]!=0);
		}else if(k==6){
			printf("%lld\n",st[0]&st[j]==0);
		}else if(k==7){
			printf("%lld\n",__builtin_popcountll(st[0]&st[j]));
		}else{
			printf("%lld\n",st[0]&st[j]);
		}
	}
	return 0;
}
