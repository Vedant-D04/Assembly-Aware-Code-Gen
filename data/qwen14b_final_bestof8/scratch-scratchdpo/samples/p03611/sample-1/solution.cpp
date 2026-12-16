#include<cstdio>
using namespace std;
int main(){
	int n;
	scanf("%d",&n);
	int a[n];
	for(int i=0;i<n;i++)scanf("%d",a+i);
	int mi=*min_element(a,a+n),ma=*max_element(a,a+n);
	int ans=0;
	for(int x=mi;x<=ma;x++){
		int c=0;
		for(int i=0;i<n;i++){
			if(a[i]==x)c++;
			else if(a[i]<x&&x-a[i]<=1)c++;
			else if(a[i]>x&&a[i]-x<=1)c++;
		}
		ans=max(ans,c);
	}
	printf("%d\n",ans);
	return 0;
}
