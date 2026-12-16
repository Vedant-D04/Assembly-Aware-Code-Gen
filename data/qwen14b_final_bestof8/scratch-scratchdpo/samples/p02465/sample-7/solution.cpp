#include<cstdio>
using namespace std;
int n,m,a,b,i,j=0,tot=0,ans[200005];
int main(){
	scanf("%d",&n);
	while(n--){
		scanf("%d",&a);
		if(!j||ans[j-1]!=a)ans[j++]=a;
	}
	scanf("%d",&m);
	while(m--){
		scanf("%d",&b);
		while(j&&ans[j-1]==b)j--;
	}
	for(i=0;i<j;i++)printf("%d\n",ans[i]);
	return 0;
}
