#include <cstdio>
#include <algorithm>
using namespace std;
int n,a[100005],b[100005];
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	for(int i=1;i<=n;i++){
		b[a[i]+1]++;
		b[a[i]]--;
		b[a[i]-1]++;
	}
	for(int i=1;i<=100000;i++)b[i]+=b[i-1];
	printf("%d",*max_element(b+1,b+100001));
	return 0;
}
