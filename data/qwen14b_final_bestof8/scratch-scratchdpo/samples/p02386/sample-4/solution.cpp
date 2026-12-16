#include <cstdio>
using namespace std;
int a[110],b[110],c[110],d[110],e[110],f[110];
int main(){
	int i,j,n;
	scanf("%d",&n);
	for(i=1;i<=n;i++) scanf("%d%d%d%d%d%d",&a[i],&b[i],&c[i],&d[i],&e[i],&f[i]);
	for(i=1;i<n;i++)
		for(j=i+1;j<=n;j++){
			if((a[i]==a[j]||a[i]==b[j]||a[i]==c[j]||a[i]==d[j]||a[i]==e[j]||a[i]==f[j])&&
			   (b[i]==a[j]||b[i]==b[j]||b[i]==c[j]||b[i]==d[j]||b[i]==e[j]||b[i]==f[j])&&
			   (c[i]==a[j]||c[i]==b[j]||c[i]==c[j]||c[i]==d[j]||c[i]==e[j]||c[i]==f[j])&&
			   (d[i]==a[j]||d[i]==b[j]||d[i]==c[j]||d[i]==d[j]||d[i]==e[j]||d[i]==f[j])&&
			   (e[i]==a[j]||e[i]==b[j]||e[i]==c[j]||e[i]==d[j]||e[i]==e[j]||e[i]==f[j])&&
			   (f[i]==a[j]||f[i]==b[j]||f[i]==c[j]||f[i]==d[j]||f[i]==e[j]||f[i]==f[j])){
				printf("No");
				return 0;
			}
		}
	printf("Yes");
	return 0;
}
