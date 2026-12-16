#include <cstdio>
int n,m,a,b,k;
char c[31][31];
int main(){
	scanf("%d%d",&n,&m);
	while(n--){
		scanf("%d",&k);
		while(k--)scanf("%d",&a),c[a][b++]=1;
	}
	for(a=1;a<=m;++a)for(b=1;b<=m;++b)if(c[a][b]!=c[b][a])goto end;
	printf("%d",m-end);
	return 0;
end:	return printf("%d",a-1);
}
