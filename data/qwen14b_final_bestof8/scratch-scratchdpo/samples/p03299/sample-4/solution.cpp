#include<cstdio>
#include<algorithm>
using namespace std;
int f[105],n,h[105];
long long t=1000000007;
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++)
		scanf("%d",&h[i]);
	f[1]=2;
	for(int i=2;i<=n;i++){
		int w=min(h[i-1],h[i])-1;
		if(w<0)
			w=0;
		f[i]=(f[i-1]*((long long)w+1))%t;
	}
	printf("%d\n",f[n]);
	return 0;
}
