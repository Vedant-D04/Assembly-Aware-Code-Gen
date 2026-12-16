#include<cstdio>
long long s[10],n,q,m;
int main(){
	scanf("%lld",&n);
	for(int i=0;i<n;i++){
		int k;
		scanf("%d",&k);
		while(k--){
			int x;
			scanf("%d",&x);
			s[i]|=(1LL<<x);
		}
	}
	scanf("%lld",&q);
	while(q--){
		int op;
		scanf("%d%lld",&op,&m);
		if(op==0)printf("%lld\n",s[m]>>m&1);
		else if(op==1)s[m]|=s[m];
		else if(op==2)s[m]&=~s[m];
		else if(op==3)s[m]^=s[m];
		else if(op==4)printf("%lld\n",s[m]==s[m]);
		else if(op==5)printf("%lld\n",s[m]&s[m]);
		else if(op==6)printf("%lld\n",~s[m]&s[m]);
		else if(op==7)printf("%lld\n",__builtin_popcountll(s[m]&s[m]));
		else if(op==8)printf("%lld\n",s[m]&s[m]);
	}
	return 0;
}
