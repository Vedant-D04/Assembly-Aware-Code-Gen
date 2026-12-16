#include<cstdio>
#include<algorithm>
using namespace std;
typedef long long LL;
LL A[100005],B[100005];
int main(){
	int n;
	scanf("%d",&n);
	for(int i=0;i<n;i++)
		scanf("%lld",A+i);
	for(int i=0;i<n;i++)
		scanf("%lld",B+i);
	LL sumA=0,sumB=0;
	for(int i=0;i<n;i++){
		sumA+=A[i];
		sumB+=B[i];
	}
	if(sumA<sumB){
		printf("-1\n");
		return 0;
	}
	int ans=0;
	for(int i=0;i<n;i++){
		if(A[i]<B[i]){
			ans++;
			A[i]=B[i];
		}
	}
	printf("%d\n",ans);
	return 0;
}
