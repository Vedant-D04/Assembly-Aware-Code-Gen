#include<cstdio>
int n,h[5005],p[5005],s=0;
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++)scanf("%d%d",&h[i],&p[i]);
	for(int i=1;i<=n;i++){
		int t=0;
		for(int j=1;j<=n;j++)
			if(p[j] && (t+h[j]<=s || !h[j]))t+=p[j]--;
		if(t==s)break;
		s=t;
	}
	printf("%d",s);
}
