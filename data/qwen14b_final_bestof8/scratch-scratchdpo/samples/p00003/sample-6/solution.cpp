#include<cstdio>
int main(){
	int T,a,b,c;
	scanf("%d",&T);
	while(T--){
		scanf("%d%d%d",&a,&b,&c);
		int maxn=a>b?(a>c?a:c):(b>c?b:c);
		if(maxn*maxn==(a*a+b*b+c*c-maxn*maxn))puts("YES");
		else puts("NO");
	}
	return 0;
}
