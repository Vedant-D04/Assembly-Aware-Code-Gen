#include<cstdio>
using namespace std;
int n, ans;
bool a[10001];
int main(){
	while (scanf("%d",&n)!=EOF){
		ans = 0;
		for (int i=0;i<=n;i++)a[i] = true;
		a[0] = false; a[1] = false;
		for (int i=2;i<=n;i++){
			if (a[i]){
				ans++;
				for (int j=i+i;j<=n;j+=i)a[j] = false;
			}
		}
		printf("%d\n",ans);
	}
	return 0;
}
