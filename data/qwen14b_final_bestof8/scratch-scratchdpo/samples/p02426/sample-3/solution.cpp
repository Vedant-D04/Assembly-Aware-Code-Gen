#include<cstdio>
using namespace std;
int n,m[11],k,q,a,b;
int main(){
	scanf("%d",&n);
	for(int i=0;i<n;++i){
		scanf("%d",&k);
		while(k--){
			scanf("%d",&a);
			m[i]|=1ll<<a;
		}
	}
	scanf("%d",&q);
	while(q--){
		scanf("%d%d",&a,&b);
		if(a==0)puts((m[b]&(1ll<<a))?"1":"0");
		else if(a==1)m[b]|=m[a];
		else if(a==2)m[b]&=~m[a];
		else if(a==3)m[b]^=m[a];
		else if(a==4)puts((m[b]&m[a])==m[a]?"1":"0");
		else if(a==5)puts((m[b]&m[a])?"1":"0");
		else if(a==6)puts(((m[b]&m[a])==0)?"1":"0");
		else if(a==7)printf("%d\n",__builtin_popcountll(m[b]&m[a]));
		else printf("%lld\n",m[b]&m[a]);
	}
	return 0;
}
