#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
int n,m;
int x,y,v;
int a[100005][3];
int main(){
	scanf("%d%d",&n,&m);
	scanf("%d",&x);
	for (int i=1;i<=x;i++){
		scanf("%d%d%d",&a[i][1],&a[i][2],&a[i][3]);
	}
	if (x==n*m){
		int flag=1;
		for (int i=1;i<=x;i++){
			if (a[i][3]!=0){
				flag=0;
			}
		}
		if (flag){
			printf("Yes\n");
		}else{
			printf("No\n");
		}
		return 0;
	}
	if ((n+m-1)&1){
		printf("No\n");
		return 0;
	}
	int flag=1;
	for (int i=1;i<=x;i++){
		int t=a[i][1]+a[i][2];
		if (t&1){
			if (a[i][3]&1){
				a[i][3]--;
			}else{
				a[i][3]++;
			}
			t--;
		}
		if (t==0){
			if (a[i][3]%2!=0){
				flag=0;
			}
		}else{
			if (a[i][3]%2!=1){
				flag=0;
			}
		}
	}
	if (flag){
		printf("Yes\n");
	}else{
		printf("No\n");
	}
	return 0;
}
