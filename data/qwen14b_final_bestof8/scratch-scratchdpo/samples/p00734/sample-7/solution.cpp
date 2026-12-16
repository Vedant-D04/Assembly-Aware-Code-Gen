#include<cstdio>
int Taro[101],Hanako[101];
int main(){
	int n,m;
	while(scanf("%d%d",&n,&m),n|m){
		int sumT=0,sumH=0;
		for(int i=0;i<n;++i)scanf("%d",Taro+i),sumT+=Taro[i];
		for(int i=0;i<m;++i)scanf("%d",Hanako+i),sumH+=Hanako[i];
		int d=sumT-sumH;
		if(d==0){puts("-1");continue;}
		int ans=10000;
		for(int i=0;i<n;++i){
			for(int j=0;j<m;++j){
				if(d==-2*Taro[i]+2*Hanako[j]&&Taro[i]+Hanako[j]<ans){
					ans=Taro[i]+Hanako[j];
				}
			}
		}
		if(ans<10000)printf("%d %d\n",Taro[i],Hanako[j]);
		else puts("-1");
	}
	return 0;
}
