#include<cstdio>
int n,k,a[19],b[1<<18];
int main(){
	scanf("%d%d",&n,&k);
	for(int i=0;i<k;++i)scanf("%d",a+i);
	for(int i=0;i<(1<<k);++i){
		int x=0;
		for(int j=0;j<k;++j)if(i&(1<<j))x|=1<<a[j];
		b[i]=x;
	}
	for(int i=0;i<(1<<k);++i){
		printf("%d:",b[i]);
		for(int j=0;j<k;++j)if(i&(1<<j))printf(" %d",a[j]);
		puts("");
	}
	return 0;
}
