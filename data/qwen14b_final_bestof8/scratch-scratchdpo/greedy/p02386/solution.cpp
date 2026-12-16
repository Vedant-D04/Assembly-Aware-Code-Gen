#include <cstdio>
#include <algorithm>
using namespace std;
int n,a[100][6];
bool check(int x,int y){
	for (int i=0;i<6;i++)
		if (a[x][i]!=a[y][(i+3)%6]) return false;
	return true;
}
int main(){
	scanf("%d",&n);
	for (int i=0;i<n;i++)
		for (int j=0;j<6;j++) scanf("%d",&a[i][j]);
	sort(a,a+n);
	bool flag=true;
	for (int i=0;i<n-1;i++)
		if (check(i,i+1)){
			flag=false;
			break;
		}
	if (flag) printf("Yes\n");
	else printf("No\n");
	return 0;
}
