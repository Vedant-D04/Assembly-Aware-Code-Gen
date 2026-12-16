#include<cstdio>
int n,a,b,q,x,c,y,h,z;
char ans[1000001];
bool m[1000001],f[1000001];
int main(){
	scanf("%d%d%d%d",&n,&a,&b,&q);
	while(a--)scanf("%d %c",&x,&c),ans[x]=c,m[x]=1;
	while(b--){
		scanf("%d%d",&y,&h);
		if(h==0)continue;
		int len=y-x;
		for(int i=0;i<len;i++){
			ans[y+i]=ans[h+i];
			m[y+i]=m[h+i]|1;
		}
	}
	while(q--)scanf("%d",&z),(f[z]|=m[z])?printf("%c",ans[z]):printf("?");
	return 0;
}
