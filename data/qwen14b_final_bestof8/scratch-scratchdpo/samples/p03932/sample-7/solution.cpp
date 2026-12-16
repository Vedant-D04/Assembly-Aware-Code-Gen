#include<cstdio>
int H,W,A[201][201],ans=0;
int main(){
	scanf("%d%d",&H,&W);
	for(int i=1;i<=H;i++)
		for(int j=1;j<=W;j++)
			scanf("%d",A[i]+j);
	for(int i=1;i<=H;i++){
		int s=0;
		for(int j=1;j<=W;j++)s+=A[i][j];
		ans=s>ans?s:ans;
	}
	for(int j=1;j<=W;j++){
		int s=0;
		for(int i=1;i<=H;i++)s+=A[i][j];
		ans=s>ans?s:ans;
	}
	printf("%d\n",ans);
	return 0;
}
