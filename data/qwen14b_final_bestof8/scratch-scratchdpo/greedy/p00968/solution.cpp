#include<cstdio>
#include<algorithm>
using namespace std;
char s[1005][10],t[10];
int n,m;
bool cmp(char *a,char *b){
	int i=0,j=0;
	while(a[i]&&b[j]){
		if(isdigit(a[i])&&isdigit(b[j])){
			int x=0,y=0;
			while(isdigit(a[i]))x=x*10+a[i++]-'0';
			while(isdigit(b[j]))y=y*10+b[j++]-'0';
			if(x!=y)return x<y;
		}
		else{
			if(a[i]!=b[j])return a[i]<b[j];
			i++,j++;
		}
	}
	return i==0;
}
int main(){
	scanf("%d",&n);
	for(int i=0;i<=n;i++)scanf("%s",s[i]);
	for(int i=1;i<=n;i++){
		if(cmp(s[i],s[0]))printf("-");
		else printf("+");
	}
	return 0;
}
