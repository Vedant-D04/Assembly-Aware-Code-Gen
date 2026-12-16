#include<cstdio>
using namespace std;
int n,m,ans=1,a[100005];
char s[100005];
int main(){
	scanf("%d%s",&n,s+1);
	for(int i=1;i<=n;i++){
		if(s[i]==s[i+n]){
			a[m++]=i;
		}
		else{
			printf("0");
			return 0;
		}
	}
	for(int i=0;i<m/2;i++){
		ans=(long long)ans*(m-i)%1000000007;
	}
	printf("%d",ans);
	return 0;
}
