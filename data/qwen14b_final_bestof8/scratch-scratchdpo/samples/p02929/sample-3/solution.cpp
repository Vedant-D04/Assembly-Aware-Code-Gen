#include<cstdio>
int n,m,a[200005],b[200005],c[200005],s,t,d,ans;
char ch;
int main(){
	scanf("%d",&n);
	while(n--){
		scanf(" %c",&ch);
		if(ch=='B') m++;
	}
	if(m&1){puts("0");return 0;}
	m/=2;
	s=0;t=0;ans=1;
	for(int i=1;i<=m*2;i++){
		scanf(" %c",&ch);
		if(ch=='B'){
			a[++t]=i-s;
			b[t]=a[t]-a[t-1];
			c[t]=b[t]-(c[t-1]+1);
			ans=ans*(long long)c[t]%1000000007;
		}
		else s++;
	}
	printf("%d",ans);
	return 0;
}
