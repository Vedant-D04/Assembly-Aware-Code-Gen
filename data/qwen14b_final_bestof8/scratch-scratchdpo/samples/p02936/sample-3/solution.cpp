#include<cstdio>
using namespace std;
int n,m,fa[200005],c[200005];
inline int read(){
	int x=0,f=1;char ch;
	while(ch=getchar(),ch<'0'||ch>'9'){
		if(ch=='-')f=-1;
	}
	while(ch>='0'&&ch<='9'){
		x=x*10+ch-'0';
		ch=getchar();
	}
	return x*f;
}
void add(int x,int k){
	while(x<=n){
		c[x]+=k;
		x+=x&(-x);
	}
}
int getsum(int x){
	int ans=0;
	while(x>=1){
		ans+=c[x];
		x-=x&(-x);
	}
	return ans;
}
int main(){
	n=read();m=read();
	for(int i=2;i<=n;i++){
		fa[i]=read();
		add(i,0);add(fa[i],0);
	}
	for(int i=1;i<=m;i++){
		int p=read(),x=read();
		add(p,x);add(fa[p],-x);
	}
	for(int i=1;i<=n;i++){
		printf("%d ",getsum(i));
	}
	return 0;
}
