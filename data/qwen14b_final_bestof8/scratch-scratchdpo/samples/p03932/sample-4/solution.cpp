#include<cstdio>
int h,w,mn=1e9+7,s,dp[201][201],st[201][201],d[4]={1,0,-1,0};
char c;
void add(int &x,int y){if((x+=y)>=mn)x-=mn;}
int main(){
	scanf("%d%d",&h,&w);
	for(int i=1;i<=h;++i){
		for(int j=1;j<=w;++j){
			while((c=getchar())==' '||c=='
');scanf("%d",&s);
			add(mn,s);
			dp[i][j]=s;
		}
	}
	for(int i=h;i;--i)
		for(int j=w;j;--j){
			int t=dp[i][j];
			for(int k=0;k<4;++k){
				int x=i+d[k],y=j+d[3-k];
				if(x>0&&x<=h&&y>0&&y<=w&&st[x][y]<t){
					st[x][y]=t;
					add(dp[x][y],t);
				}
			}
		}
	printf("%d",dp[h][w]);
}
