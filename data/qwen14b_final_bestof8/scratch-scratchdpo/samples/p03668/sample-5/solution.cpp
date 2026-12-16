#include<stdio.h>
#include<algorithm>
using namespace std;
int n,a[100001],b[100001];
int main(){
	scanf("%d",&n);
	for(int i=0;i<n-1;i++){
		int x,y;
		scanf("%d%d",&x,&y);
		if(x==1||y==1){
			a[i]=1;
		}
		else{
			b[i]=1;
		}
	}
	int ans=accumulate(a,a+n-1,0)-accumulate(b,b+n-1,0);
	if(ans>0){
		printf("Alice\n");
	}
	else{
		printf("Bob\n");
	}
}
