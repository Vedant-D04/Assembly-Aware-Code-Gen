#include<cstdio>
using namespace std;
char s[37][3];
int n,a[37],b[37];
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++)scanf("%s",s[i]),a[i]=b[i]=i;
	for(int i=1;i<=n-1;i++)
		for(int j=n;j>=i+1;j--)
			if(s[a[j]][1]<s[a[j-1]][1])swap(a[j],a[j-1]);
	for(int i=1;i<=n;i++)printf("%s ",s[a[i]]);
	puts("Stable");
	int t;
	for(int i=1;i<=n-1;i++){
		t=i;
		for(int j=i+1;j<=n;j++)
			if(s[b[j]][1]<s[b[t]][1])t=j;
		swap(b[i],b[t]);
	}
	for(int i=1;i<=n;i++)printf("%s ",s[b[i]]);
	for(int i=1;i<=n-1;i++)
		for(int j=i+1;j<=n;j++)
			if(s[b[i]][1]==s[b[j]][1]&&b[i]>b[j]){
				puts("Not stable");
				return 0;
			}
	puts("Stable");
	return 0;
}
