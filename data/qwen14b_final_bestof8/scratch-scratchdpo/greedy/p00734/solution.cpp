#include <cstdio>
#include <algorithm>
using namespace std;
int main(){
	int n,m;
	while(scanf("%d%d",&n,&m)!=EOF){
		if(n==0&&m==0)break;
		int taro[n],hanako[m];
		int sumt=0,sumh=0;
		for(int i=0;i<n;i++){
			scanf("%d",taro+i);
			sumt+=taro[i];
		}
		for(int i=0;i<m;i++){
			scanf("%d",hanako+i);
			sumh+=hanako[i];
		}
		sort(taro,taro+n);
		sort(hanako,hanako+m);
		int ans=-1,anst=0,ansh=0;
		for(int i=0;i<n;i++){
			for(int j=0;j<m;j++){
				int diff=taro[i]-hanako[j];
				if(diff==sumh-sumt){
					ans=diff;
					anst=taro[i];
					ansh=hanako[j];
					break;
				}
				else if(diff<sumh-sumt&&diff>ans){
					ans=diff;
					anst=taro[i];
					ansh=hanako[j];
				}
			}
			if(ans==sumh-sumt)break;
		}
		if(ans==-1)printf("-1\n");
		else printf("%d %d\n",anst,ansh);
	}
	return 0;
}
