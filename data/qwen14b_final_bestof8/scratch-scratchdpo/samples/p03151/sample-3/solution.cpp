#include <cstdio>
using namespace std;
int n,a,b,c,d;
long long A,B,C,D,E,F,G;
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++){
		scanf("%d%d",&a,&b);
		A+=a;B+=b;C+=max(a-b,0);D+=min(a,b);
	}
	if(B>A){puts("-1");return 0;}
	if(A==B){puts("0");return 0;}
	if(C==A-B){printf("%d\n",n);return 0;}
	for(int i=1;i<=n;i++){
		scanf("%d%d",&a,&b);
		if(a<b){E+=b-a;continue;}
		if(a>b){F+=a-b;}
	}
	if(E>D||F>C){puts("-1");return 0;}
	G=D-E;
	printf("%lld\n",A-B-G);
	return 0;
}
