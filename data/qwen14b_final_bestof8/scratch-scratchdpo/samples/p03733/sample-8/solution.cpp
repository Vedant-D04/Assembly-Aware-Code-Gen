#include<stdio.h>
int main(){
	long n,t;
	scanf("%ld %ld",&n,&t);
	long ti,pre=-1,ans=0;
	while(n--){
		scanf("%ld",&ti);
		if(ti-pre>=t) ans+=t;
		else ans+=ti-pre;
		pre=ti;
	}
	printf("%ld\n",ans);
	return 0;
}
