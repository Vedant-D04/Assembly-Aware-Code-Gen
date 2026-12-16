#include <cstdio>
using namespace std;

int main(){
	int x,y;
	while(scanf("%d%d",&x,&y)!=EOF){
		if(x==0&&y==0) break;
		int ans=0,loop=0;
		bool flag=true;
		int m[1000001]={0};
		while(1){
			x*=10;
			if(flag){
				if(x/y!=0){
					ans++;
					x%=y;
				}else{
					printf("%d %d\n",ans,0);
					flag=false;
				}
			}else{
				if(m[x]!=0){
					printf("%d %d\n",ans-loop,m[x]-loop);
					break;
				}else{
					m[x]=++loop;
					if(x/y!=0){
						ans++;
						x%=y;
					}else{
						printf("%d %d\n",ans-loop,0);
						break;
					}
				}
			}
		}
	}
	return 0;
}
