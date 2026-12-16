#include<cstdio>
#include<algorithm>
using namespace std;
int n,a[100010],b[100010];
char s[100010];
int main(){
	scanf("%s",s);
	n=strlen(s);
	for(int i=0;i<n;i++){
		if(s[i]=='g')a[i+1]=a[i]+1; else a[i+1]=a[i];
	}
	for(int i=n-1;i>=0;i--){
		if(s[i]=='p')b[i]=b[i+1]+1; else b[i]=b[i+1];
	}
	int ans=0;
	for(int i=1;i<=n;i++){
		ans=max(ans,min(a[i],b[i]));
	}
	printf("%d\n",ans);
	return 0;
}
