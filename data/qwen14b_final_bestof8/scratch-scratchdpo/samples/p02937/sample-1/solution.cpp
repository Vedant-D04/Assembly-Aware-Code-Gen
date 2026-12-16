#include<cstdio>
using namespace std;
char s[100005],t[100005];
int n,m,j=0,k=0,ans;
int main(){
	scanf("%s%s",s,t);
	n=strlen(s);
	m=strlen(t);
	while(j<m){
		k++;
		if(s[k%n]==t[j]){
			j++;
		}
	}
	if(j==m){
		ans=(k+n-1)/n;
		printf("%d",ans);
	}
	else{
		printf("-1");
	}
	return 0;
}
