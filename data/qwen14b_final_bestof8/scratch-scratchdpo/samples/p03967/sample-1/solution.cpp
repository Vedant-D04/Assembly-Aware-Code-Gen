#include<cstdio>
#include<algorithm>
using namespace std;
int n,x,y,d[100010];
char s[100010];
int main(){
	scanf("%s",s+1);
	n=strlen(s+1);
	for(int i=1;i<=n;i++){
		if(s[i]=='p')d[++x]=1;
		else d[++y]=0;
	}
	x=min(x,y);
	y=min(x,y);
	int ans=0;
	sort(d+1,d+x+1);
	for(int i=1;i<=x;i++)ans+=d[i];
	sort(d+1,d+y+1);
	for(int i=1;i<=y;i++)ans-=d[i];
	printf("%d\n",ans);
}
