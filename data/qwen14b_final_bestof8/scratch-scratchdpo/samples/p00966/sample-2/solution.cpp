#include<cstdio>
using namespace std;
char ans[1000000001];
int main(){
	int n,a,b,q,x,y,h,k,t;
	scanf("%d%d%d%d",&n,&a,&b,&q);
	for(k=0;k<a;k++){
		scanf("%d %c",&x,&ans[x]);
	}
	for(k=0;k<b;k++){
		scanf("%d%d",&y,&h);
		if(h==0){
			continue;
		}
		t=y-h;
		for(x=0;x<t;x++){
			if(ans[y+x]==0||ans[y+x]==ans[h+x]){
				ans[y+x]=ans[h+x];
			}else{
				ans[y+x]='?';
			}
		}
	}
	for(k=0;k<q;k++){
		scanf("%d",&x);
		if(ans[x]!=0){
			printf("%c",ans[x]);
		}else{
			printf("?");
		}
	}
	return 0;
}
