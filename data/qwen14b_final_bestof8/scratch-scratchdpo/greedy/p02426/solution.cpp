#include<cstdio>
#include<cstring>
using namespace std;
int n,m,q,a[10],b[64];
char c[10];
int main(){
	scanf("%d",&n);
	for(int i=0;i<n;i++){
		int k;
		scanf("%d",&k);
		while(k--){
			int x;
			scanf("%d",&x);
			a[i]|=(1<<x);
		}
	}
	scanf("%d",&q);
	while(q--){
		int op,x;
		scanf("%d%d",&op,&x);
		if(op==0){
			printf("%d\n",((a[x]>>x)&1));
		}
		else if(op==1){
			b[0]|=a[x];
		}
		else if(op==2){
			b[0]&=~a[x];
		}
		else if(op==3){
			b[0]^=a[x];
		}
		else if(op==4){
			printf("%d\n",((b[0]&a[x])==a[x]));
		}
		else if(op==5){
			printf("%d\n",((b[0]&a[x])!=0));
		}
		else if(op==6){
			printf("%d\n",((b[0]&a[x])==0));
		}
		else if(op==7){
			int cnt=0;
			for(int i=0;i<64;i++){
				if(((b[0]>>i)&1)&&((a[x]>>i)&1))cnt++;
			}
			printf("%d\n",cnt);
		}
		else if(op==8){
			int ans=0;
			for(int i=0;i<64;i++){
				if(((b[0]>>i)&1)&&((a[x]>>i)&1)){
					ans+=i;
				}
			}
			printf("%d\n",ans);
		}
	}
	return 0;
}
