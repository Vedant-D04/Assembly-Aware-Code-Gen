#include<cstdio>
int s[10][10];
int dx[]={0,1,1,1,0,-1,-1,-1},dy[]={-1,-1,0,1,1,1,0,-1};
int main(){
	int n,x,y,z,maxn=0;
	scanf("%d,%d,%d",&x,&y,&z);
	while(x>=0){
		n++;
		s[x][y]+=z;
		if(s[x][y]>maxn)maxn=s[x][y];
		for(int i=0;i<8;i++){
			int nx=x+dx[i],ny=y+dy[i];
			if(nx<0||nx>=10||ny<0||ny>=10)continue;
			s[nx][ny]+=(z-1);
			if(s[nx][ny]>maxn)maxn=s[nx][ny];
		}
		scanf("%d,%d,%d",&x,&y,&z);
	}
	int ans=0;
	for(int i=0;i<10;i++)
		for(int j=0;j<10;j++)
			if(!s[i][j])ans++;
	printf("%d\n%d",ans,maxn);
	return 0;
}
