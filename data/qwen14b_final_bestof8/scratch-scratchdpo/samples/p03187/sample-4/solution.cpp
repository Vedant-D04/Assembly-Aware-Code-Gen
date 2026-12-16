#include<cstdio>
int l,n,t,d;
long long ans=0;
int main(){
	scanf("%d%d",&l,&n);
	while(n--){
		scanf("%d",&t);
		if(t<d){
			ans+=l-d+t;
		}else{
			ans+=t-d;
		}
		d=t;
	}
	if(l-d>d)ans+=l-d+d*2;
	else ans+=d*2-l+d;
	printf("%lld\n",ans);
	return 0;
}
