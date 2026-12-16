#include<cstdio>
int n,k,x,mask,t;
char s[30];
int main(){
	scanf("%d%d",&n,&k);
	while(k--){
		scanf("%d",&x);
		for(int i=0;i<n;++i){
			if(x&(1<<i)){
				s[i]=1;
			}
		}
	}
	for(mask=(1<<n)-1;mask>=0;--mask){
		t=0;
		for(int i=0;i<n;++i){
			if(s[i]&&(mask&(1<<i))){
				t|=1<<i;
			}
		}
		printf("%d:",t);
		for(int i=0;i<n;++i){
			if(t&(1<<i))printf(" %d",i);
		}
		printf("\n");
	}
	return 0;
}
